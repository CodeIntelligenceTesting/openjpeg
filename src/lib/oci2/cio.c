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
 * Copyright (c) 2008, 2011-2012, Centre National d'Etudes Spatiales (CNES), FR
 * Copyright (c) 2012, CS Systemes d'Information, France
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

/* ----------------------------------------------------------------------- */


/* ----------------------------------------------------------------------- */

void ci_write_bytes_BE(CI_BYTE * p_buffer, CI_UINT32 p_value,
                        CI_UINT32 p_nb_bytes)
{
    const CI_BYTE * l_data_ptr = ((const CI_BYTE *) &p_value) + sizeof(
                                      CI_UINT32) - p_nb_bytes;

    assert(p_nb_bytes > 0 && p_nb_bytes <=  sizeof(CI_UINT32));

    memcpy(p_buffer, l_data_ptr, p_nb_bytes);
}

void ci_write_bytes_LE(CI_BYTE * p_buffer, CI_UINT32 p_value,
                        CI_UINT32 p_nb_bytes)
{
    const CI_BYTE * l_data_ptr = ((const CI_BYTE *) &p_value) + p_nb_bytes - 1;
    CI_UINT32 i;

    assert(p_nb_bytes > 0 && p_nb_bytes <= sizeof(CI_UINT32));

    for (i = 0; i < p_nb_bytes; ++i) {
        *(p_buffer++) = *(l_data_ptr--);
    }
}

void ci_read_bytes_BE(const CI_BYTE * p_buffer, CI_UINT32 * p_value,
                       CI_UINT32 p_nb_bytes)
{
    CI_BYTE * l_data_ptr = ((CI_BYTE *) p_value);

    assert(p_nb_bytes > 0 && p_nb_bytes <= sizeof(CI_UINT32));

    *p_value = 0;
    memcpy(l_data_ptr + sizeof(CI_UINT32) - p_nb_bytes, p_buffer, p_nb_bytes);
}

void ci_read_bytes_LE(const CI_BYTE * p_buffer, CI_UINT32 * p_value,
                       CI_UINT32 p_nb_bytes)
{
    CI_BYTE * l_data_ptr = ((CI_BYTE *) p_value) + p_nb_bytes - 1;
    CI_UINT32 i;

    assert(p_nb_bytes > 0 && p_nb_bytes <= sizeof(CI_UINT32));

    *p_value = 0;
    for (i = 0; i < p_nb_bytes; ++i) {
        *(l_data_ptr--) = *(p_buffer++);
    }
}

void ci_write_double_BE(CI_BYTE * p_buffer, CI_FLOAT64 p_value)
{
    const CI_BYTE * l_data_ptr = ((const CI_BYTE *) &p_value);
    memcpy(p_buffer, l_data_ptr, sizeof(CI_FLOAT64));
}

void ci_write_double_LE(CI_BYTE * p_buffer, CI_FLOAT64 p_value)
{
    const CI_BYTE * l_data_ptr = ((const CI_BYTE *) &p_value) + sizeof(
                                      CI_FLOAT64) - 1;
    CI_UINT32 i;
    for (i = 0; i < sizeof(CI_FLOAT64); ++i) {
        *(p_buffer++) = *(l_data_ptr--);
    }
}

void ci_read_double_BE(const CI_BYTE * p_buffer, CI_FLOAT64 * p_value)
{
    CI_BYTE * l_data_ptr = ((CI_BYTE *) p_value);
    memcpy(l_data_ptr, p_buffer, sizeof(CI_FLOAT64));
}

void ci_read_double_LE(const CI_BYTE * p_buffer, CI_FLOAT64 * p_value)
{
    CI_BYTE * l_data_ptr = ((CI_BYTE *) p_value) + sizeof(CI_FLOAT64) - 1;
    CI_UINT32 i;
    for (i = 0; i < sizeof(CI_FLOAT64); ++i) {
        *(l_data_ptr--) = *(p_buffer++);
    }
}

void ci_write_float_BE(CI_BYTE * p_buffer, CI_FLOAT32 p_value)
{
    const CI_BYTE * l_data_ptr = ((const CI_BYTE *) &p_value);
    memcpy(p_buffer, l_data_ptr, sizeof(CI_FLOAT32));
}

void ci_write_float_LE(CI_BYTE * p_buffer, CI_FLOAT32 p_value)
{
    const CI_BYTE * l_data_ptr = ((const CI_BYTE *) &p_value) + sizeof(
                                      CI_FLOAT32) - 1;
    CI_UINT32 i;
    for (i = 0; i < sizeof(CI_FLOAT32); ++i) {
        *(p_buffer++) = *(l_data_ptr--);
    }
}

void ci_read_float_BE(const CI_BYTE * p_buffer, CI_FLOAT32 * p_value)
{
    CI_BYTE * l_data_ptr = ((CI_BYTE *) p_value);
    memcpy(l_data_ptr, p_buffer, sizeof(CI_FLOAT32));
}

void ci_read_float_LE(const CI_BYTE * p_buffer, CI_FLOAT32 * p_value)
{
    CI_BYTE * l_data_ptr = ((CI_BYTE *) p_value) + sizeof(CI_FLOAT32) - 1;
    CI_UINT32 i;
    for (i = 0; i < sizeof(CI_FLOAT32); ++i) {
        *(l_data_ptr--) = *(p_buffer++);
    }
}

ci_stream_t* CI_CALLCONV ci_stream_create(CI_SIZE_T p_buffer_size,
        CI_BOOL l_is_input)
{
    ci_stream_private_t * l_stream = 00;
    l_stream = (ci_stream_private_t*) ci_calloc(1, sizeof(ci_stream_private_t));
    if (! l_stream) {
        return 00;
    }

    l_stream->m_buffer_size = p_buffer_size;
    l_stream->m_stored_data = (CI_BYTE *) ci_malloc(p_buffer_size);
    if (! l_stream->m_stored_data) {
        ci_free(l_stream);
        return 00;
    }

    l_stream->m_current_data = l_stream->m_stored_data;

    if (l_is_input) {
        l_stream->m_status |= CI_STREAM_STATUS_INPUT;
        l_stream->m_ci_skip = ci_stream_read_skip;
        l_stream->m_ci_seek = ci_stream_read_seek;
    } else {
        l_stream->m_status |= CI_STREAM_STATUS_OUTPUT;
        l_stream->m_ci_skip = ci_stream_write_skip;
        l_stream->m_ci_seek = ci_stream_write_seek;
    }

    l_stream->m_read_fn = ci_stream_default_read;
    l_stream->m_write_fn = ci_stream_default_write;
    l_stream->m_skip_fn = ci_stream_default_skip;
    l_stream->m_seek_fn = ci_stream_default_seek;

    return (ci_stream_t *) l_stream;
}

ci_stream_t* CI_CALLCONV ci_stream_default_create(CI_BOOL l_is_input)
{
    return ci_stream_create(CI_J2K_STREAM_CHUNK_SIZE, l_is_input);
}

void CI_CALLCONV ci_stream_destroy(ci_stream_t* p_stream)
{
    ci_stream_private_t* l_stream = (ci_stream_private_t*) p_stream;

    if (l_stream) {
        if (l_stream->m_free_user_data_fn) {
            l_stream->m_free_user_data_fn(l_stream->m_user_data);
        }
        ci_free(l_stream->m_stored_data);
        l_stream->m_stored_data = 00;
        ci_free(l_stream);
    }
}

void CI_CALLCONV ci_stream_set_read_function(ci_stream_t* p_stream,
        ci_stream_read_fn p_function)
{
    ci_stream_private_t* l_stream = (ci_stream_private_t*) p_stream;

    if ((!l_stream) || (!(l_stream->m_status & CI_STREAM_STATUS_INPUT))) {
        return;
    }

    l_stream->m_read_fn = p_function;
}

void CI_CALLCONV ci_stream_set_seek_function(ci_stream_t* p_stream,
        ci_stream_seek_fn p_function)
{
    ci_stream_private_t* l_stream = (ci_stream_private_t*) p_stream;

    if (!l_stream) {
        return;
    }
    l_stream->m_seek_fn = p_function;
}

void CI_CALLCONV ci_stream_set_write_function(ci_stream_t* p_stream,
        ci_stream_write_fn p_function)
{
    ci_stream_private_t* l_stream = (ci_stream_private_t*) p_stream;

    if ((!l_stream) || (!(l_stream->m_status & CI_STREAM_STATUS_OUTPUT))) {
        return;
    }

    l_stream->m_write_fn = p_function;
}

void CI_CALLCONV ci_stream_set_skip_function(ci_stream_t* p_stream,
        ci_stream_skip_fn p_function)
{
    ci_stream_private_t* l_stream = (ci_stream_private_t*) p_stream;

    if (! l_stream) {
        return;
    }

    l_stream->m_skip_fn = p_function;
}

void CI_CALLCONV ci_stream_set_user_data(ci_stream_t* p_stream,
        void * p_data, ci_stream_free_user_data_fn p_function)
{
    ci_stream_private_t* l_stream = (ci_stream_private_t*) p_stream;
    if (!l_stream) {
        return;
    }
    l_stream->m_user_data = p_data;
    l_stream->m_free_user_data_fn = p_function;
}

void CI_CALLCONV ci_stream_set_user_data_length(ci_stream_t* p_stream,
        CI_UINT64 data_length)
{
    ci_stream_private_t* l_stream = (ci_stream_private_t*) p_stream;
    if (!l_stream) {
        return;
    }
    l_stream->m_user_data_length = data_length;
}

CI_SIZE_T ci_stream_read_data(ci_stream_private_t * p_stream,
                                CI_BYTE * p_buffer, CI_SIZE_T p_size, ci_event_mgr_t * p_event_mgr)
{
    CI_SIZE_T l_read_nb_bytes = 0;
    if (p_stream->m_bytes_in_buffer >= p_size) {
        memcpy(p_buffer, p_stream->m_current_data, p_size);
        p_stream->m_current_data += p_size;
        p_stream->m_bytes_in_buffer -= p_size;
        l_read_nb_bytes += p_size;
        p_stream->m_byte_offset += (CI_OFF_T)p_size;
        return l_read_nb_bytes;
    }

    /* we are now in the case when the remaining data if not sufficient */
    if (p_stream->m_status & CI_STREAM_STATUS_END) {
        l_read_nb_bytes += p_stream->m_bytes_in_buffer;
        memcpy(p_buffer, p_stream->m_current_data, p_stream->m_bytes_in_buffer);
        p_stream->m_current_data += p_stream->m_bytes_in_buffer;
        p_stream->m_byte_offset += (CI_OFF_T)p_stream->m_bytes_in_buffer;
        p_stream->m_bytes_in_buffer = 0;
        return l_read_nb_bytes ? l_read_nb_bytes : (CI_SIZE_T) - 1;
    }

    /* the flag is not set, we copy data and then do an actual read on the stream */
    if (p_stream->m_bytes_in_buffer) {
        l_read_nb_bytes += p_stream->m_bytes_in_buffer;
        memcpy(p_buffer, p_stream->m_current_data, p_stream->m_bytes_in_buffer);
        p_stream->m_current_data = p_stream->m_stored_data;
        p_buffer += p_stream->m_bytes_in_buffer;
        p_size -= p_stream->m_bytes_in_buffer;
        p_stream->m_byte_offset += (CI_OFF_T)p_stream->m_bytes_in_buffer;
        p_stream->m_bytes_in_buffer = 0;
    } else {
        /* case where we are already at the end of the buffer
           so reset the m_current_data to point to the start of the
           stored buffer to get ready to read from disk*/
        p_stream->m_current_data = p_stream->m_stored_data;
    }

    for (;;) {
        /* we should read less than a chunk -> read a chunk */
        if (p_size < p_stream->m_buffer_size) {
            /* we should do an actual read on the media */
            p_stream->m_bytes_in_buffer = p_stream->m_read_fn(p_stream->m_stored_data,
                                          p_stream->m_buffer_size, p_stream->m_user_data);

            if (p_stream->m_bytes_in_buffer == (CI_SIZE_T) - 1) {
                /* end of stream */
                ci_event_msg(p_event_mgr, EVT_INFO, "Stream reached its end !\n");

                p_stream->m_bytes_in_buffer = 0;
                p_stream->m_status |= CI_STREAM_STATUS_END;
                /* end of stream */
                return l_read_nb_bytes ? l_read_nb_bytes : (CI_SIZE_T) - 1;
            } else if (p_stream->m_bytes_in_buffer < p_size) {
                /* not enough data */
                l_read_nb_bytes += p_stream->m_bytes_in_buffer;
                memcpy(p_buffer, p_stream->m_current_data, p_stream->m_bytes_in_buffer);
                p_stream->m_current_data = p_stream->m_stored_data;
                p_buffer += p_stream->m_bytes_in_buffer;
                p_size -= p_stream->m_bytes_in_buffer;
                p_stream->m_byte_offset += (CI_OFF_T)p_stream->m_bytes_in_buffer;
                p_stream->m_bytes_in_buffer = 0;
            } else {
                l_read_nb_bytes += p_size;
                memcpy(p_buffer, p_stream->m_current_data, p_size);
                p_stream->m_current_data += p_size;
                p_stream->m_bytes_in_buffer -= p_size;
                p_stream->m_byte_offset += (CI_OFF_T)p_size;
                return l_read_nb_bytes;
            }
        } else {
            /* direct read on the dest buffer */
            p_stream->m_bytes_in_buffer = p_stream->m_read_fn(p_buffer, p_size,
                                          p_stream->m_user_data);

            if (p_stream->m_bytes_in_buffer == (CI_SIZE_T) - 1) {
                /*  end of stream */
                ci_event_msg(p_event_mgr, EVT_INFO, "Stream reached its end !\n");

                p_stream->m_bytes_in_buffer = 0;
                p_stream->m_status |= CI_STREAM_STATUS_END;
                /* end of stream */
                return l_read_nb_bytes ? l_read_nb_bytes : (CI_SIZE_T) - 1;
            } else if (p_stream->m_bytes_in_buffer < p_size) {
                /* not enough data */
                l_read_nb_bytes += p_stream->m_bytes_in_buffer;
                p_stream->m_current_data = p_stream->m_stored_data;
                p_buffer += p_stream->m_bytes_in_buffer;
                p_size -= p_stream->m_bytes_in_buffer;
                p_stream->m_byte_offset += (CI_OFF_T)p_stream->m_bytes_in_buffer;
                p_stream->m_bytes_in_buffer = 0;
            } else {
                /* we have read the exact size */
                l_read_nb_bytes += p_stream->m_bytes_in_buffer;
                p_stream->m_byte_offset += (CI_OFF_T)p_stream->m_bytes_in_buffer;
                p_stream->m_current_data = p_stream->m_stored_data;
                p_stream->m_bytes_in_buffer = 0;
                return l_read_nb_bytes;
            }
        }
    }
}

CI_SIZE_T ci_stream_write_data(ci_stream_private_t * p_stream,
                                 const CI_BYTE * p_buffer,
                                 CI_SIZE_T p_size,
                                 ci_event_mgr_t * p_event_mgr)
{
    CI_SIZE_T l_remaining_bytes = 0;
    CI_SIZE_T l_write_nb_bytes = 0;

    if (p_stream->m_status & CI_STREAM_STATUS_ERROR) {
        return (CI_SIZE_T) - 1;
    }

    for (;;) {
        l_remaining_bytes = p_stream->m_buffer_size - p_stream->m_bytes_in_buffer;

        /* we have more memory than required */
        if (l_remaining_bytes >= p_size) {
            memcpy(p_stream->m_current_data, p_buffer, p_size);

            p_stream->m_current_data += p_size;
            p_stream->m_bytes_in_buffer += p_size;
            l_write_nb_bytes += p_size;
            p_stream->m_byte_offset += (CI_OFF_T)p_size;

            return l_write_nb_bytes;
        }

        /* we copy data and then do an actual read on the stream */
        if (l_remaining_bytes) {
            l_write_nb_bytes += l_remaining_bytes;

            memcpy(p_stream->m_current_data, p_buffer, l_remaining_bytes);

            p_stream->m_current_data = p_stream->m_stored_data;

            p_buffer += l_remaining_bytes;
            p_size -= l_remaining_bytes;
            p_stream->m_bytes_in_buffer += l_remaining_bytes;
            p_stream->m_byte_offset += (CI_OFF_T)l_remaining_bytes;
        }

        if (! ci_stream_flush(p_stream, p_event_mgr)) {
            return (CI_SIZE_T) - 1;
        }
    }

}

CI_BOOL ci_stream_flush(ci_stream_private_t * p_stream,
                          ci_event_mgr_t * p_event_mgr)
{
    /* the number of bytes written on the media. */
    CI_SIZE_T l_current_write_nb_bytes = 0;

    p_stream->m_current_data = p_stream->m_stored_data;

    while (p_stream->m_bytes_in_buffer) {
        /* we should do an actual write on the media */
        l_current_write_nb_bytes = p_stream->m_write_fn(p_stream->m_current_data,
                                   p_stream->m_bytes_in_buffer,
                                   p_stream->m_user_data);

        if (l_current_write_nb_bytes == (CI_SIZE_T) - 1) {
            p_stream->m_status |= CI_STREAM_STATUS_ERROR;
            ci_event_msg(p_event_mgr, EVT_INFO, "Error on writing stream!\n");

            return CI_FALSE;
        }

        p_stream->m_current_data += l_current_write_nb_bytes;
        p_stream->m_bytes_in_buffer -= l_current_write_nb_bytes;
    }

    p_stream->m_current_data = p_stream->m_stored_data;

    return CI_TRUE;
}

CI_OFF_T ci_stream_read_skip(ci_stream_private_t * p_stream,
                               CI_OFF_T p_size, ci_event_mgr_t * p_event_mgr)
{
    CI_OFF_T l_skip_nb_bytes = 0;
    CI_OFF_T l_current_skip_nb_bytes = 0;

    assert(p_size >= 0);

    if (p_stream->m_bytes_in_buffer >= (CI_SIZE_T)p_size) {
        p_stream->m_current_data += p_size;
        /* it is safe to cast p_size to CI_SIZE_T since it is <= m_bytes_in_buffer
        which is of type CI_SIZE_T */
        p_stream->m_bytes_in_buffer -= (CI_SIZE_T)p_size;
        l_skip_nb_bytes += p_size;
        p_stream->m_byte_offset += l_skip_nb_bytes;
        return l_skip_nb_bytes;
    }

    /* we are now in the case when the remaining data if not sufficient */
    if (p_stream->m_status & CI_STREAM_STATUS_END) {
        l_skip_nb_bytes += (CI_OFF_T)p_stream->m_bytes_in_buffer;
        p_stream->m_current_data += p_stream->m_bytes_in_buffer;
        p_stream->m_bytes_in_buffer = 0;
        p_stream->m_byte_offset += l_skip_nb_bytes;
        return l_skip_nb_bytes ? l_skip_nb_bytes : (CI_OFF_T) - 1;
    }

    /* the flag is not set, we copy data and then do an actual skip on the stream */
    if (p_stream->m_bytes_in_buffer) {
        l_skip_nb_bytes += (CI_OFF_T)p_stream->m_bytes_in_buffer;
        p_stream->m_current_data = p_stream->m_stored_data;
        p_size -= (CI_OFF_T)p_stream->m_bytes_in_buffer;
        p_stream->m_bytes_in_buffer = 0;
    }

    while (p_size > 0) {
        /* Check if we are going beyond the end of file. Most skip_fn do not */
        /* check that, but we must be careful not to advance m_byte_offset */
        /* beyond m_user_data_length, otherwise */
        /* ci_stream_get_number_byte_left() will assert. */
        if ((CI_UINT64)(p_stream->m_byte_offset + l_skip_nb_bytes + p_size) >
                p_stream->m_user_data_length) {
            ci_event_msg(p_event_mgr, EVT_INFO, "Stream reached its end !\n");

            p_stream->m_byte_offset += l_skip_nb_bytes;
            l_skip_nb_bytes = (CI_OFF_T)(p_stream->m_user_data_length -
                                          (CI_UINT64)p_stream->m_byte_offset);

            ci_stream_read_seek(p_stream, (CI_OFF_T)p_stream->m_user_data_length,
                                 p_event_mgr);
            p_stream->m_status |= CI_STREAM_STATUS_END;

            /* end if stream */
            return l_skip_nb_bytes ? l_skip_nb_bytes : (CI_OFF_T) - 1;
        }

        /* we should do an actual skip on the media */
        l_current_skip_nb_bytes = p_stream->m_skip_fn(p_size, p_stream->m_user_data);
        if (l_current_skip_nb_bytes == (CI_OFF_T) - 1) {
            ci_event_msg(p_event_mgr, EVT_INFO, "Stream reached its end !\n");

            p_stream->m_status |= CI_STREAM_STATUS_END;
            p_stream->m_byte_offset += l_skip_nb_bytes;
            /* end if stream */
            return l_skip_nb_bytes ? l_skip_nb_bytes : (CI_OFF_T) - 1;
        }
        p_size -= l_current_skip_nb_bytes;
        l_skip_nb_bytes += l_current_skip_nb_bytes;
    }

    p_stream->m_byte_offset += l_skip_nb_bytes;

    return l_skip_nb_bytes;
}

CI_OFF_T ci_stream_write_skip(ci_stream_private_t * p_stream,
                                CI_OFF_T p_size, ci_event_mgr_t * p_event_mgr)
{
    CI_BOOL l_is_written = 0;
    CI_OFF_T l_current_skip_nb_bytes = 0;
    CI_OFF_T l_skip_nb_bytes = 0;

    if (p_stream->m_status & CI_STREAM_STATUS_ERROR) {
        return (CI_OFF_T) - 1;
    }

    /* we should flush data */
    l_is_written = ci_stream_flush(p_stream, p_event_mgr);
    if (! l_is_written) {
        p_stream->m_status |= CI_STREAM_STATUS_ERROR;
        p_stream->m_bytes_in_buffer = 0;
        return (CI_OFF_T) - 1;
    }
    /* then skip */

    while (p_size > 0) {
        /* we should do an actual skip on the media */
        l_current_skip_nb_bytes = p_stream->m_skip_fn(p_size, p_stream->m_user_data);

        if (l_current_skip_nb_bytes == (CI_OFF_T) - 1) {
            ci_event_msg(p_event_mgr, EVT_INFO, "Stream error!\n");

            p_stream->m_status |= CI_STREAM_STATUS_ERROR;
            p_stream->m_byte_offset += l_skip_nb_bytes;
            /* end if stream */
            return l_skip_nb_bytes ? l_skip_nb_bytes : (CI_OFF_T) - 1;
        }
        p_size -= l_current_skip_nb_bytes;
        l_skip_nb_bytes += l_current_skip_nb_bytes;
    }

    p_stream->m_byte_offset += l_skip_nb_bytes;

    return l_skip_nb_bytes;
}

CI_OFF_T ci_stream_tell(const ci_stream_private_t * p_stream)
{
    return p_stream->m_byte_offset;
}

CI_OFF_T ci_stream_get_number_byte_left(const ci_stream_private_t * p_stream)
{
    assert(p_stream->m_byte_offset >= 0);
    assert(p_stream->m_user_data_length >= (CI_UINT64)p_stream->m_byte_offset);
    return p_stream->m_user_data_length ?
           (CI_OFF_T)(p_stream->m_user_data_length) - p_stream->m_byte_offset :
           0;
}

CI_OFF_T ci_stream_skip(ci_stream_private_t * p_stream, CI_OFF_T p_size,
                          ci_event_mgr_t * p_event_mgr)
{
    assert(p_size >= 0);
    return p_stream->m_ci_skip(p_stream, p_size, p_event_mgr);
}

CI_BOOL ci_stream_read_seek(ci_stream_private_t * p_stream, CI_OFF_T p_size,
                              ci_event_mgr_t * p_event_mgr)
{
    CI_ARG_NOT_USED(p_event_mgr);
    p_stream->m_current_data = p_stream->m_stored_data;
    p_stream->m_bytes_in_buffer = 0;

    if (!(p_stream->m_seek_fn(p_size, p_stream->m_user_data))) {
        p_stream->m_status |= CI_STREAM_STATUS_END;
        return CI_FALSE;
    } else {
        /* reset stream status */
        p_stream->m_status &= (~CI_STREAM_STATUS_END);
        p_stream->m_byte_offset = p_size;

    }

    return CI_TRUE;
}

CI_BOOL ci_stream_write_seek(ci_stream_private_t * p_stream,
                               CI_OFF_T p_size, ci_event_mgr_t * p_event_mgr)
{
    if (! ci_stream_flush(p_stream, p_event_mgr)) {
        p_stream->m_status |= CI_STREAM_STATUS_ERROR;
        return CI_FALSE;
    }

    p_stream->m_current_data = p_stream->m_stored_data;
    p_stream->m_bytes_in_buffer = 0;

    if (! p_stream->m_seek_fn(p_size, p_stream->m_user_data)) {
        p_stream->m_status |= CI_STREAM_STATUS_ERROR;
        return CI_FALSE;
    } else {
        p_stream->m_byte_offset = p_size;
    }

    return CI_TRUE;
}

CI_BOOL ci_stream_seek(ci_stream_private_t * p_stream, CI_OFF_T p_size,
                         struct ci_event_mgr * p_event_mgr)
{
    assert(p_size >= 0);
    return p_stream->m_ci_seek(p_stream, p_size, p_event_mgr);
}

CI_BOOL ci_stream_has_seek(const ci_stream_private_t * p_stream)
{
    return p_stream->m_seek_fn != ci_stream_default_seek;
}

CI_SIZE_T ci_stream_default_read(void * p_buffer, CI_SIZE_T p_nb_bytes,
                                   void * p_user_data)
{
    CI_ARG_NOT_USED(p_buffer);
    CI_ARG_NOT_USED(p_nb_bytes);
    CI_ARG_NOT_USED(p_user_data);
    return (CI_SIZE_T) - 1;
}

CI_SIZE_T ci_stream_default_write(void * p_buffer, CI_SIZE_T p_nb_bytes,
                                    void * p_user_data)
{
    CI_ARG_NOT_USED(p_buffer);
    CI_ARG_NOT_USED(p_nb_bytes);
    CI_ARG_NOT_USED(p_user_data);
    return (CI_SIZE_T) - 1;
}

CI_OFF_T ci_stream_default_skip(CI_OFF_T p_nb_bytes, void * p_user_data)
{
    CI_ARG_NOT_USED(p_nb_bytes);
    CI_ARG_NOT_USED(p_user_data);
    return (CI_OFF_T) - 1;
}

CI_BOOL ci_stream_default_seek(CI_OFF_T p_nb_bytes, void * p_user_data)
{
    CI_ARG_NOT_USED(p_nb_bytes);
    CI_ARG_NOT_USED(p_user_data);
    return CI_FALSE;
}
