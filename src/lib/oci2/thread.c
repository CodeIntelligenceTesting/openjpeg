/*
 * The copyright in this software is being made available under the 2-clauses
 * BSD License, included below. This software may be subject to other third
 * party and contributor rights, including patent rights, and no such rights
 * are granted under this license.
 *
 * Copyright (c) 2016, Even Rouault
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS `AS IS'
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#include <assert.h>

#ifdef MUTEX_win32

/* Some versions of x86_64-w64-mingw32-gc -m32 resolve InterlockedCompareExchange() */
/* as __sync_val_compare_and_swap_4 but fails to link it. As this protects against */
/* a rather unlikely race, skip it */
#if !(defined(__MINGW32__) && defined(__i386__))
#define HAVE_INTERLOCKED_COMPARE_EXCHANGE 1
#endif

#include <windows.h>
#include <process.h>

#include "ci_includes.h"

CI_BOOL CI_CALLCONV ci_has_thread_support(void)
{
    return CI_TRUE;
}

int CI_CALLCONV ci_get_num_cpus(void)
{
    SYSTEM_INFO info;
    DWORD dwNum;
    GetSystemInfo(&info);
    dwNum = info.dwNumberOfProcessors;
    if (dwNum < 1) {
        return 1;
    }
    return (int)dwNum;
}

struct ci_mutex_t {
    CRITICAL_SECTION cs;
};

ci_mutex_t* ci_mutex_create(void)
{
    ci_mutex_t* mutex = (ci_mutex_t*) ci_malloc(sizeof(ci_mutex_t));
    if (!mutex) {
        return NULL;
    }
    InitializeCriticalSectionAndSpinCount(&(mutex->cs), 4000);
    return mutex;
}

void ci_mutex_lock(ci_mutex_t* mutex)
{
    EnterCriticalSection(&(mutex->cs));
}

void ci_mutex_unlock(ci_mutex_t* mutex)
{
    LeaveCriticalSection(&(mutex->cs));
}

void ci_mutex_destroy(ci_mutex_t* mutex)
{
    if (!mutex) {
        return;
    }
    DeleteCriticalSection(&(mutex->cs));
    ci_free(mutex);
}

struct ci_cond_waiter_list_t {
    HANDLE hEvent;
    struct ci_cond_waiter_list_t* next;
};
typedef struct ci_cond_waiter_list_t ci_cond_waiter_list_t;

struct ci_cond_t {
    ci_mutex_t             *internal_mutex;
    ci_cond_waiter_list_t  *waiter_list;
};

static DWORD TLSKey = 0;
static volatile LONG inTLSLockedSection = 0;
static volatile int TLSKeyInit = CI_FALSE;

ci_cond_t* ci_cond_create(void)
{
    ci_cond_t* cond = (ci_cond_t*) ci_malloc(sizeof(ci_cond_t));
    if (!cond) {
        return NULL;
    }

    /* Make sure that the TLS key is allocated in a thread-safe way */
    /* We cannot use a global mutex/critical section since its creation itself would not be */
    /* thread-safe, so use InterlockedCompareExchange trick */
    while (CI_TRUE) {

#if HAVE_INTERLOCKED_COMPARE_EXCHANGE
        if (InterlockedCompareExchange(&inTLSLockedSection, 1, 0) == 0)
#endif
        {
            if (!TLSKeyInit) {
                TLSKey = TlsAlloc();
                TLSKeyInit = CI_TRUE;
            }
#if HAVE_INTERLOCKED_COMPARE_EXCHANGE
            InterlockedCompareExchange(&inTLSLockedSection, 0, 1);
#endif
            break;
        }
    }

    if (TLSKey == TLS_OUT_OF_INDEXES) {
        ci_free(cond);
        return NULL;
    }
    cond->internal_mutex = ci_mutex_create();
    if (cond->internal_mutex == NULL) {
        ci_free(cond);
        return NULL;
    }
    cond->waiter_list = NULL;
    return cond;
}

void ci_cond_wait(ci_cond_t* cond, ci_mutex_t* mutex)
{
    ci_cond_waiter_list_t* item;
    HANDLE hEvent = (HANDLE) TlsGetValue(TLSKey);
    if (hEvent == NULL) {
        hEvent = CreateEvent(NULL, /* security attributes */
                             0,    /* manual reset = no */
                             0,    /* initial state = unsignaled */
                             NULL  /* no name */);
        assert(hEvent);

        TlsSetValue(TLSKey, hEvent);
    }

    /* Insert the waiter into the waiter list of the condition */
    ci_mutex_lock(cond->internal_mutex);

    item = (ci_cond_waiter_list_t*)ci_malloc(sizeof(ci_cond_waiter_list_t));
    assert(item != NULL);

    item->hEvent = hEvent;
    item->next = cond->waiter_list;

    cond->waiter_list = item;

    ci_mutex_unlock(cond->internal_mutex);

    /* Release the client mutex before waiting for the event being signaled */
    ci_mutex_unlock(mutex);

    /* Ideally we would check that we do not get WAIT_FAILED but it is hard */
    /* to report a failure. */
    WaitForSingleObject(hEvent, INFINITE);

    /* Reacquire the client mutex */
    ci_mutex_lock(mutex);
}

void ci_cond_signal(ci_cond_t* cond)
{
    ci_cond_waiter_list_t* psIter;

    /* Signal the first registered event, and remove it from the list */
    ci_mutex_lock(cond->internal_mutex);

    psIter = cond->waiter_list;
    if (psIter != NULL) {
        SetEvent(psIter->hEvent);
        cond->waiter_list = psIter->next;
        ci_free(psIter);
    }

    ci_mutex_unlock(cond->internal_mutex);
}

void ci_cond_destroy(ci_cond_t* cond)
{
    if (!cond) {
        return;
    }
    ci_mutex_destroy(cond->internal_mutex);
    assert(cond->waiter_list == NULL);
    ci_free(cond);
}

struct ci_thread_t {
    ci_thread_fn thread_fn;
    void* user_data;
    HANDLE hThread;
};

static unsigned int __stdcall ci_thread_callback_adapter(void *info)
{
    ci_thread_t* thread = (ci_thread_t*) info;
    HANDLE hEvent = NULL;

    thread->thread_fn(thread->user_data);

    /* Free the handle possible allocated by a cond */
    while (CI_TRUE) {
        /* Make sure TLSKey is not being created just at that moment... */
#if HAVE_INTERLOCKED_COMPARE_EXCHANGE
        if (InterlockedCompareExchange(&inTLSLockedSection, 1, 0) == 0)
#endif
        {
            if (TLSKeyInit) {
                hEvent = (HANDLE) TlsGetValue(TLSKey);
            }
#if HAVE_INTERLOCKED_COMPARE_EXCHANGE
            InterlockedCompareExchange(&inTLSLockedSection, 0, 1);
#endif
            break;
        }
    }
    if (hEvent) {
        CloseHandle(hEvent);
    }

    return 0;
}

ci_thread_t* ci_thread_create(ci_thread_fn thread_fn, void* user_data)
{
    ci_thread_t* thread;

    assert(thread_fn);

    thread = (ci_thread_t*) ci_malloc(sizeof(ci_thread_t));
    if (!thread) {
        return NULL;
    }
    thread->thread_fn = thread_fn;
    thread->user_data = user_data;

    thread->hThread = (HANDLE)_beginthreadex(NULL, 0,
                      ci_thread_callback_adapter, thread, 0, NULL);

    if (thread->hThread == NULL) {
        ci_free(thread);
        return NULL;
    }
    return thread;
}

void ci_thread_join(ci_thread_t* thread)
{
    WaitForSingleObject(thread->hThread, INFINITE);
    CloseHandle(thread->hThread);

    ci_free(thread);
}

#elif MUTEX_pthread

#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

/* Moved after all system includes, and in particular pthread.h, so as to */
/* avoid poisoning issuing with malloc() use in pthread.h with ulibc (#1013) */
#include "ci_includes.h"

CI_BOOL CI_CALLCONV ci_has_thread_support(void)
{
    return CI_TRUE;
}

int CI_CALLCONV ci_get_num_cpus(void)
{
#ifdef _SC_NPROCESSORS_ONLN
    return (int)sysconf(_SC_NPROCESSORS_ONLN);
#else
    return 1;
#endif
}

struct ci_mutex_t {
    pthread_mutex_t mutex;
};

ci_mutex_t* ci_mutex_create(void)
{
    ci_mutex_t* mutex = (ci_mutex_t*) ci_calloc(1U, sizeof(ci_mutex_t));
    if (mutex != NULL) {
        if (pthread_mutex_init(&mutex->mutex, NULL) != 0) {
            ci_free(mutex);
            mutex = NULL;
        }
    }
    return mutex;
}

void ci_mutex_lock(ci_mutex_t* mutex)
{
    pthread_mutex_lock(&(mutex->mutex));
}

void ci_mutex_unlock(ci_mutex_t* mutex)
{
    pthread_mutex_unlock(&(mutex->mutex));
}

void ci_mutex_destroy(ci_mutex_t* mutex)
{
    if (!mutex) {
        return;
    }
    pthread_mutex_destroy(&(mutex->mutex));
    ci_free(mutex);
}

struct ci_cond_t {
    pthread_cond_t cond;
};

ci_cond_t* ci_cond_create(void)
{
    ci_cond_t* cond = (ci_cond_t*) ci_malloc(sizeof(ci_cond_t));
    if (!cond) {
        return NULL;
    }
    if (pthread_cond_init(&(cond->cond), NULL) != 0) {
        ci_free(cond);
        return NULL;
    }
    return cond;
}

void ci_cond_wait(ci_cond_t* cond, ci_mutex_t* mutex)
{
    pthread_cond_wait(&(cond->cond), &(mutex->mutex));
}

void ci_cond_signal(ci_cond_t* cond)
{
    int ret = pthread_cond_signal(&(cond->cond));
    (void)ret;
    assert(ret == 0);
}

void ci_cond_destroy(ci_cond_t* cond)
{
    if (!cond) {
        return;
    }
    pthread_cond_destroy(&(cond->cond));
    ci_free(cond);
}


struct ci_thread_t {
    ci_thread_fn thread_fn;
    void* user_data;
    pthread_t thread;
};

static void* ci_thread_callback_adapter(void* info)
{
    ci_thread_t* thread = (ci_thread_t*) info;
    thread->thread_fn(thread->user_data);
    return NULL;
}

ci_thread_t* ci_thread_create(ci_thread_fn thread_fn, void* user_data)
{
    pthread_attr_t attr;
    ci_thread_t* thread;

    assert(thread_fn);

    thread = (ci_thread_t*) ci_malloc(sizeof(ci_thread_t));
    if (!thread) {
        return NULL;
    }
    thread->thread_fn = thread_fn;
    thread->user_data = user_data;

    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);
    if (pthread_create(&(thread->thread), &attr,
                       ci_thread_callback_adapter, (void *) thread) != 0) {
        ci_free(thread);
        return NULL;
    }
    return thread;
}

void ci_thread_join(ci_thread_t* thread)
{
    void* status;
    pthread_join(thread->thread, &status);

    ci_free(thread);
}

#else
/* Stub implementation */

#include "ci_includes.h"

CI_BOOL CI_CALLCONV ci_has_thread_support(void)
{
    return CI_FALSE;
}

int CI_CALLCONV ci_get_num_cpus(void)
{
    return 1;
}

ci_mutex_t* ci_mutex_create(void)
{
    return NULL;
}

void ci_mutex_lock(ci_mutex_t* mutex)
{
    (void) mutex;
}

void ci_mutex_unlock(ci_mutex_t* mutex)
{
    (void) mutex;
}

void ci_mutex_destroy(ci_mutex_t* mutex)
{
    (void) mutex;
}

ci_cond_t* ci_cond_create(void)
{
    return NULL;
}

void ci_cond_wait(ci_cond_t* cond, ci_mutex_t* mutex)
{
    (void) cond;
    (void) mutex;
}

void ci_cond_signal(ci_cond_t* cond)
{
    (void) cond;
}

void ci_cond_destroy(ci_cond_t* cond)
{
    (void) cond;
}

ci_thread_t* ci_thread_create(ci_thread_fn thread_fn, void* user_data)
{
    (void) thread_fn;
    (void) user_data;
    return NULL;
}

void ci_thread_join(ci_thread_t* thread)
{
    (void) thread;
}

#endif

typedef struct {
    int key;
    void* value;
    ci_tls_free_func ci_free_func;
} ci_tls_key_val_t;

struct ci_tls_t {
    ci_tls_key_val_t* key_val;
    int                key_val_count;
};

static ci_tls_t* ci_tls_new(void)
{
    return (ci_tls_t*) ci_calloc(1, sizeof(ci_tls_t));
}

static void ci_tls_destroy(ci_tls_t* tls)
{
    int i;
    if (!tls) {
        return;
    }
    for (i = 0; i < tls->key_val_count; i++) {
        if (tls->key_val[i].ci_free_func) {
            tls->key_val[i].ci_free_func(tls->key_val[i].value);
        }
    }
    ci_free(tls->key_val);
    ci_free(tls);
}

void* ci_tls_get(ci_tls_t* tls, int key)
{
    int i;
    for (i = 0; i < tls->key_val_count; i++) {
        if (tls->key_val[i].key == key) {
            return tls->key_val[i].value;
        }
    }
    return NULL;
}

CI_BOOL ci_tls_set(ci_tls_t* tls, int key, void* value,
                     ci_tls_free_func ci_free_func)
{
    ci_tls_key_val_t* new_key_val;
    int i;

    if (tls->key_val_count == INT_MAX) {
        return CI_FALSE;
    }
    for (i = 0; i < tls->key_val_count; i++) {
        if (tls->key_val[i].key == key) {
            if (tls->key_val[i].ci_free_func) {
                tls->key_val[i].ci_free_func(tls->key_val[i].value);
            }
            tls->key_val[i].value = value;
            tls->key_val[i].ci_free_func = ci_free_func;
            return CI_TRUE;
        }
    }
    new_key_val = (ci_tls_key_val_t*) ci_realloc(tls->key_val,
                  ((size_t)tls->key_val_count + 1U) * sizeof(ci_tls_key_val_t));
    if (!new_key_val) {
        return CI_FALSE;
    }
    tls->key_val = new_key_val;
    new_key_val[tls->key_val_count].key = key;
    new_key_val[tls->key_val_count].value = value;
    new_key_val[tls->key_val_count].ci_free_func = ci_free_func;
    tls->key_val_count ++;
    return CI_TRUE;
}


typedef struct {
    ci_job_fn          job_fn;
    void               *user_data;
} ci_worker_thread_job_t;

typedef struct {
    ci_thread_pool_t   *tp;
    ci_thread_t        *thread;
    int                  marked_as_waiting;

    ci_mutex_t         *mutex;
    ci_cond_t          *cond;
} ci_worker_thread_t;

typedef enum {
    CIWTS_OK,
    CIWTS_STOP,
    CIWTS_ERROR
} ci_worker_thread_state;

struct ci_job_list_t {
    ci_worker_thread_job_t* job;
    struct ci_job_list_t* next;
};
typedef struct ci_job_list_t ci_job_list_t;

struct ci_worker_thread_list_t {
    ci_worker_thread_t* worker_thread;
    struct ci_worker_thread_list_t* next;
};
typedef struct ci_worker_thread_list_t ci_worker_thread_list_t;

struct ci_thread_pool_t {
    ci_worker_thread_t*             worker_threads;
    int                              worker_threads_count;
    ci_cond_t*                      cond;
    ci_mutex_t*                     mutex;
    volatile ci_worker_thread_state state;
    ci_job_list_t*                  job_queue;
    volatile int                     pending_jobs_count;
    ci_worker_thread_list_t*        waiting_worker_thread_list;
    int                              waiting_worker_thread_count;
    ci_tls_t*                       tls;
    int                              signaling_threshold;
};

static CI_BOOL ci_thread_pool_setup(ci_thread_pool_t* tp, int num_threads);
static ci_worker_thread_job_t* ci_thread_pool_get_next_job(
    ci_thread_pool_t* tp,
    ci_worker_thread_t* worker_thread,
    CI_BOOL signal_job_finished);

ci_thread_pool_t* ci_thread_pool_create(int num_threads)
{
    ci_thread_pool_t* tp;

    tp = (ci_thread_pool_t*) ci_calloc(1, sizeof(ci_thread_pool_t));
    if (!tp) {
        return NULL;
    }
    tp->state = CIWTS_OK;

    if (num_threads <= 0) {
        tp->tls = ci_tls_new();
        if (!tp->tls) {
            ci_free(tp);
            tp = NULL;
        }
        return tp;
    }

    tp->mutex = ci_mutex_create();
    if (!tp->mutex) {
        ci_free(tp);
        return NULL;
    }
    if (!ci_thread_pool_setup(tp, num_threads)) {
        ci_thread_pool_destroy(tp);
        return NULL;
    }
    return tp;
}

static void ci_worker_thread_function(void* user_data)
{
    ci_worker_thread_t* worker_thread;
    ci_thread_pool_t* tp;
    ci_tls_t* tls;
    CI_BOOL job_finished = CI_FALSE;

    worker_thread = (ci_worker_thread_t*) user_data;
    tp = worker_thread->tp;
    tls = ci_tls_new();

    while (CI_TRUE) {
        ci_worker_thread_job_t* job = ci_thread_pool_get_next_job(tp, worker_thread,
                                       job_finished);
        if (job == NULL) {
            break;
        }

        if (job->job_fn) {
            job->job_fn(job->user_data, tls);
        }
        ci_free(job);
        job_finished = CI_TRUE;
    }

    ci_tls_destroy(tls);
}

static CI_BOOL ci_thread_pool_setup(ci_thread_pool_t* tp, int num_threads)
{
    int i;
    CI_BOOL bRet = CI_TRUE;

    assert(num_threads > 0);

    tp->cond = ci_cond_create();
    if (tp->cond == NULL) {
        return CI_FALSE;
    }

    tp->worker_threads = (ci_worker_thread_t*) ci_calloc((size_t)num_threads,
                         sizeof(ci_worker_thread_t));
    if (tp->worker_threads == NULL) {
        return CI_FALSE;
    }
    tp->worker_threads_count = num_threads;

    for (i = 0; i < num_threads; i++) {
        tp->worker_threads[i].tp = tp;

        tp->worker_threads[i].mutex = ci_mutex_create();
        if (tp->worker_threads[i].mutex == NULL) {
            tp->worker_threads_count = i;
            bRet = CI_FALSE;
            break;
        }

        tp->worker_threads[i].cond = ci_cond_create();
        if (tp->worker_threads[i].cond == NULL) {
            ci_mutex_destroy(tp->worker_threads[i].mutex);
            tp->worker_threads_count = i;
            bRet = CI_FALSE;
            break;
        }

        tp->worker_threads[i].marked_as_waiting = CI_FALSE;

        tp->worker_threads[i].thread = ci_thread_create(ci_worker_thread_function,
                                       &(tp->worker_threads[i]));
        if (tp->worker_threads[i].thread == NULL) {
            ci_mutex_destroy(tp->worker_threads[i].mutex);
            ci_cond_destroy(tp->worker_threads[i].cond);
            tp->worker_threads_count = i;
            bRet = CI_FALSE;
            break;
        }
    }

    /* Wait all threads to be started */
    /* printf("waiting for all threads to be started\n"); */
    ci_mutex_lock(tp->mutex);
    while (tp->waiting_worker_thread_count < tp->worker_threads_count) {
        ci_cond_wait(tp->cond, tp->mutex);
    }
    ci_mutex_unlock(tp->mutex);
    /* printf("all threads started\n"); */

    if (tp->state == CIWTS_ERROR) {
        bRet = CI_FALSE;
    }

    return bRet;
}

/*
void ci_waiting()
{
    printf("waiting!\n");
}
*/

static ci_worker_thread_job_t* ci_thread_pool_get_next_job(
    ci_thread_pool_t* tp,
    ci_worker_thread_t* worker_thread,
    CI_BOOL signal_job_finished)
{
    while (CI_TRUE) {
        ci_job_list_t* top_job_iter;

        ci_mutex_lock(tp->mutex);

        if (signal_job_finished) {
            signal_job_finished = CI_FALSE;
            tp->pending_jobs_count --;
            /*printf("tp=%p, remaining jobs: %d\n", tp, tp->pending_jobs_count);*/
            if (tp->pending_jobs_count <= tp->signaling_threshold) {
                ci_cond_signal(tp->cond);
            }
        }

        if (tp->state == CIWTS_STOP) {
            ci_mutex_unlock(tp->mutex);
            return NULL;
        }
        top_job_iter = tp->job_queue;
        if (top_job_iter) {
            ci_worker_thread_job_t* job;
            tp->job_queue = top_job_iter->next;

            job = top_job_iter->job;
            ci_mutex_unlock(tp->mutex);
            ci_free(top_job_iter);
            return job;
        }

        /* ci_waiting(); */
        if (!worker_thread->marked_as_waiting) {
            ci_worker_thread_list_t* item;

            worker_thread->marked_as_waiting = CI_TRUE;
            tp->waiting_worker_thread_count ++;
            assert(tp->waiting_worker_thread_count <= tp->worker_threads_count);

            item = (ci_worker_thread_list_t*) ci_malloc(sizeof(ci_worker_thread_list_t));
            if (item == NULL) {
                tp->state = CIWTS_ERROR;
                ci_cond_signal(tp->cond);

                ci_mutex_unlock(tp->mutex);
                return NULL;
            }

            item->worker_thread = worker_thread;
            item->next = tp->waiting_worker_thread_list;
            tp->waiting_worker_thread_list = item;
        }

        /* printf("signaling that worker thread is ready\n"); */
        ci_cond_signal(tp->cond);

        ci_mutex_lock(worker_thread->mutex);
        ci_mutex_unlock(tp->mutex);

        /* printf("waiting for job\n"); */
        ci_cond_wait(worker_thread->cond, worker_thread->mutex);

        ci_mutex_unlock(worker_thread->mutex);
        /* printf("got job\n"); */
    }
}

CI_BOOL ci_thread_pool_submit_job(ci_thread_pool_t* tp,
                                    ci_job_fn job_fn,
                                    void* user_data)
{
    ci_worker_thread_job_t* job;
    ci_job_list_t* item;

    if (tp->mutex == NULL) {
        job_fn(user_data, tp->tls);
        return CI_TRUE;
    }

    job = (ci_worker_thread_job_t*)ci_malloc(sizeof(ci_worker_thread_job_t));
    if (job == NULL) {
        return CI_FALSE;
    }
    job->job_fn = job_fn;
    job->user_data = user_data;

    item = (ci_job_list_t*) ci_malloc(sizeof(ci_job_list_t));
    if (item == NULL) {
        ci_free(job);
        return CI_FALSE;
    }
    item->job = job;

    ci_mutex_lock(tp->mutex);

    tp->signaling_threshold = 100 * tp->worker_threads_count;
    while (tp->pending_jobs_count > tp->signaling_threshold) {
        /* printf("%d jobs enqueued. Waiting\n", tp->pending_jobs_count); */
        ci_cond_wait(tp->cond, tp->mutex);
        /* printf("...%d jobs enqueued.\n", tp->pending_jobs_count); */
    }

    item->next = tp->job_queue;
    tp->job_queue = item;
    tp->pending_jobs_count ++;

    if (tp->waiting_worker_thread_list) {
        ci_worker_thread_t* worker_thread;
        ci_worker_thread_list_t* next;
        ci_worker_thread_list_t* to_ci_free;

        worker_thread = tp->waiting_worker_thread_list->worker_thread;

        assert(worker_thread->marked_as_waiting);
        worker_thread->marked_as_waiting = CI_FALSE;

        next = tp->waiting_worker_thread_list->next;
        to_ci_free = tp->waiting_worker_thread_list;
        tp->waiting_worker_thread_list = next;
        tp->waiting_worker_thread_count --;

        ci_mutex_lock(worker_thread->mutex);
        ci_mutex_unlock(tp->mutex);
        ci_cond_signal(worker_thread->cond);
        ci_mutex_unlock(worker_thread->mutex);

        ci_free(to_ci_free);
    } else {
        ci_mutex_unlock(tp->mutex);
    }

    return CI_TRUE;
}

void ci_thread_pool_wait_completion(ci_thread_pool_t* tp,
                                     int max_remaining_jobs)
{
    if (tp->mutex == NULL) {
        return;
    }

    if (max_remaining_jobs < 0) {
        max_remaining_jobs = 0;
    }
    ci_mutex_lock(tp->mutex);
    tp->signaling_threshold = max_remaining_jobs;
    while (tp->pending_jobs_count > max_remaining_jobs) {
        /*printf("tp=%p, jobs before wait = %d, max_remaining_jobs = %d\n", tp, tp->pending_jobs_count, max_remaining_jobs);*/
        ci_cond_wait(tp->cond, tp->mutex);
        /*printf("tp=%p, jobs after wait = %d\n", tp, tp->pending_jobs_count);*/
    }
    ci_mutex_unlock(tp->mutex);
}

int ci_thread_pool_get_thread_count(ci_thread_pool_t* tp)
{
    return tp->worker_threads_count;
}

void ci_thread_pool_destroy(ci_thread_pool_t* tp)
{
    if (!tp) {
        return;
    }
    if (tp->cond) {
        int i;
        ci_thread_pool_wait_completion(tp, 0);

        ci_mutex_lock(tp->mutex);
        tp->state = CIWTS_STOP;
        ci_mutex_unlock(tp->mutex);

        for (i = 0; i < tp->worker_threads_count; i++) {
            ci_mutex_lock(tp->worker_threads[i].mutex);
            ci_cond_signal(tp->worker_threads[i].cond);
            ci_mutex_unlock(tp->worker_threads[i].mutex);
            ci_thread_join(tp->worker_threads[i].thread);
            ci_cond_destroy(tp->worker_threads[i].cond);
            ci_mutex_destroy(tp->worker_threads[i].mutex);
        }

        ci_free(tp->worker_threads);

        while (tp->waiting_worker_thread_list != NULL) {
            ci_worker_thread_list_t* next = tp->waiting_worker_thread_list->next;
            ci_free(tp->waiting_worker_thread_list);
            tp->waiting_worker_thread_list = next;
        }

        ci_cond_destroy(tp->cond);
    }
    ci_mutex_destroy(tp->mutex);
    ci_tls_destroy(tp->tls);
    ci_free(tp);
}
