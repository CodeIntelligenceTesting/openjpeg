/*
 * The copyright in this software is being made available under the 2-clauses
 * BSD License, included below. This software may be subject to other third
 * party and contributor rights, including patent rights, and no such rights
 * are granted under this license.
 *
 * Copyright (c) 2002-2014, Universite catholique de Louvain (UCL), Belgium
 * Copyright (c) 2002-2014, Professor Benoit Macq
 * Copyright (c) 2001-2003, David Janssens
 * Copyright (c) 2002-2003, Yannick Verschueren
 * Copyright (c) 2003-2007, Francois-Olivier Devaux
 * Copyright (c) 2003-2014, Antonin Descampe
 * Copyright (c) 2005, Herve Drolon, FreeImage Team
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

#include "ci_includes.h"

/** @defgroup BIO BIO - Individual bit input-output stream */
/*@{*/

/** @name Local static functions */
/*@{*/

/**
Read a bit
@param bio BIO handle
@return Returns the read bit
*/
static CI_UINT32 ci_bio_getbit(ci_bio_t *bio);
/**
Write a byte
@param bio BIO handle
@return Returns CI_TRUE if successful, returns CI_FALSE otherwise
*/
static CI_BOOL ci_bio_byteout(ci_bio_t *bio);
/**
Read a byte
@param bio BIO handle
@return Returns CI_TRUE if successful, returns CI_FALSE otherwise
*/
static CI_BOOL ci_bio_bytein(ci_bio_t *bio);

/*@}*/

/*@}*/

/*
==========================================================
   local functions
==========================================================
*/

static CI_BOOL ci_bio_byteout(ci_bio_t *bio)
{
    bio->buf = (bio->buf << 8) & 0xffff;
    bio->ct = bio->buf == 0xff00 ? 7 : 8;
    if ((CI_SIZE_T)bio->bp >= (CI_SIZE_T)bio->end) {
        return CI_FALSE;
    }
    *bio->bp++ = (CI_BYTE)(bio->buf >> 8);
    return CI_TRUE;
}

static CI_BOOL ci_bio_bytein(ci_bio_t *bio)
{
    bio->buf = (bio->buf << 8) & 0xffff;
    bio->ct = bio->buf == 0xff00 ? 7 : 8;
    if ((CI_SIZE_T)bio->bp >= (CI_SIZE_T)bio->end) {
        return CI_FALSE;
    }
    bio->buf |= *bio->bp++;
    return CI_TRUE;
}

static CI_UINT32 ci_bio_getbit(ci_bio_t *bio)
{
    if (bio->ct == 0) {
        ci_bio_bytein(
            bio); /* MSD: why not check the return value of this function ? */
    }
    bio->ct--;
    return (bio->buf >> bio->ct) & 1;
}

/*
==========================================================
   Bit Input/Output interface
==========================================================
*/

ci_bio_t* ci_bio_create(void)
{
    ci_bio_t *bio = (ci_bio_t*)ci_malloc(sizeof(ci_bio_t));
    return bio;
}

void ci_bio_destroy(ci_bio_t *bio)
{
    if (bio) {
        ci_free(bio);
    }
}

ptrdiff_t ci_bio_numbytes(ci_bio_t *bio)
{
    return (bio->bp - bio->start);
}

void ci_bio_init_enc(ci_bio_t *bio, CI_BYTE *bp, CI_UINT32 len)
{
    bio->start = bp;
    bio->end = bp + len;
    bio->bp = bp;
    bio->buf = 0;
    bio->ct = 8;
}

void ci_bio_init_dec(ci_bio_t *bio, CI_BYTE *bp, CI_UINT32 len)
{
    bio->start = bp;
    bio->end = bp + len;
    bio->bp = bp;
    bio->buf = 0;
    bio->ct = 0;
}

void ci_bio_putbit(ci_bio_t *bio, CI_UINT32 b)
{
    if (bio->ct == 0) {
        ci_bio_byteout(
            bio); /* MSD: why not check the return value of this function ? */
    }
    bio->ct--;
    bio->buf |= b << bio->ct;
}

void ci_bio_write(ci_bio_t *bio, CI_UINT32 v, CI_UINT32 n)
{
    CI_INT32 i;

    assert((n > 0U) && (n <= 32U));
    for (i = (CI_INT32)n - 1; i >= 0; i--) {
        ci_bio_putbit(bio, (v >> i) & 1);
    }
}

CI_UINT32 ci_bio_read(ci_bio_t *bio, CI_UINT32 n)
{
    CI_INT32 i;
    CI_UINT32 v;

    assert((n > 0U) /* && (n <= 32U)*/);
#ifdef CI_UBSAN_BUILD
    /* This assert fails for some corrupted images which are gracefully rejected */
    /* Add this assert only for ubsan build. */
    /* This is the condition for overflow not to occur below which is needed because of CI_NOSANITIZE */
    assert(n <= 32U);
#endif
    v = 0U;
    for (i = (CI_INT32)n - 1; i >= 0; i--) {
        v |= ci_bio_getbit(bio) <<
             i; /* can't overflow, ci_bio_getbit returns 0 or 1 */
    }
    return v;
}

CI_BOOL ci_bio_flush(ci_bio_t *bio)
{
    if (! ci_bio_byteout(bio)) {
        return CI_FALSE;
    }
    if (bio->ct == 7) {
        if (! ci_bio_byteout(bio)) {
            return CI_FALSE;
        }
    }
    return CI_TRUE;
}

CI_BOOL ci_bio_inalign(ci_bio_t *bio)
{
    if ((bio->buf & 0xff) == 0xff) {
        if (! ci_bio_bytein(bio)) {
            return CI_FALSE;
        }
    }
    bio->ct = 0;
    return CI_TRUE;
}
