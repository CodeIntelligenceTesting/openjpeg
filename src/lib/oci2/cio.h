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

#ifndef CI_CIO_H
#define CI_CIO_H
/**
@file cio.h
@brief Implementation of a byte input-output process (CIO)

The functions in CIO.C have for goal to realize a byte input / output process.
*/

/** @defgroup CIO CIO - byte input-output stream */
/*@{*/

#include "ci_config_private.h"

/* ----------------------------------------------------------------------- */

#if defined(CI_BIG_ENDIAN)
#define ci_write_bytes     ci_write_bytes_BE
#define ci_read_bytes      ci_read_bytes_BE
#define ci_write_double    ci_write_double_BE
#define ci_read_double     ci_read_double_BE
#define ci_write_float     ci_write_float_BE
#define ci_read_float      ci_read_float_BE
#else
#define ci_write_bytes     ci_write_bytes_LE
#define ci_read_bytes      ci_read_bytes_LE
#define ci_write_double    ci_write_double_LE
#define ci_read_double     ci_read_double_LE
#define ci_write_float     ci_write_float_LE
#define ci_read_float      ci_read_float_LE
#endif


#define CI_STREAM_STATUS_OUTPUT  0x1U
#define CI_STREAM_STATUS_INPUT   0x2U
#define CI_STREAM_STATUS_END     0x4U
#define CI_STREAM_STATUS_ERROR   0x8U

/**
Byte input-output stream.
*/
typedef struct ci_stream_private {
    /**
     * User data, be it files, ... The actual data depends on the type of the stream.
     */
    void *                  m_user_data;

    /**
     * Pointer to function to free m_user_data (NULL at initialization)
     * when destroying the stream. If pointer is NULL the function is not
     * called and the m_user_data is not freed (even if non-NULL).
     */
    ci_stream_free_user_data_fn        m_free_user_data_fn;

    /**
     * User data length
     */
    CI_UINT64              m_user_data_length;

    /**
     * Pointer to actual read function (NULL at the initialization of the cio.
     */
    ci_stream_read_fn      m_read_fn;

    /**
     * Pointer to actual write function (NULL at the initialization of the cio.
     */
    ci_stream_write_fn     m_write_fn;

    /**
     * Pointer to actual skip function (NULL at the initialization of the cio.
     * There is no seek function to prevent from back and forth slow procedures.
     */
    ci_stream_skip_fn      m_skip_fn;

    /**
     * Pointer to actual seek function (if available).
     */
    ci_stream_seek_fn      m_seek_fn;

    /**
     * Actual data stored into the stream if read from. Data is read by chunk of fixed size.
     * you should never access this data directly.
     */
    CI_BYTE *                  m_stored_data;

    /**
     * Pointer to the current read data.
     */
    CI_BYTE *                  m_current_data;

    /**
    * FIXME DOC.
    */
    CI_OFF_T(* m_ci_skip)(struct ci_stream_private *, CI_OFF_T,
                            struct ci_event_mgr *);

    /**
    * FIXME DOC.
    */
    CI_BOOL(* m_ci_seek)(struct ci_stream_private *, CI_OFF_T,
                           struct ci_event_mgr *);

    /**
     * number of bytes containing in the buffer.
     */
    CI_SIZE_T          m_bytes_in_buffer;

    /**
     * The number of bytes read/written from the beginning of the stream
     */
    CI_OFF_T           m_byte_offset;

    /**
     * The size of the buffer.
     */
    CI_SIZE_T          m_buffer_size;

    /**
     * Flags to tell the status of the stream.
     * Used with CI_STREAM_STATUS_* defines.
     */
    CI_UINT32 m_status;

}
ci_stream_private_t;

/** @name Exported functions (see also openci.h) */
/*@{*/
/* ----------------------------------------------------------------------- */
/**
 * Write some bytes to the given data buffer, this function is used in Big Endian cpus.
 * @param p_buffer      pointer the data buffer to write data to.
 * @param p_value       the value to write
 * @param p_nb_bytes    the number of bytes to write
*/
void ci_write_bytes_BE(CI_BYTE * p_buffer, CI_UINT32 p_value,
                        CI_UINT32 p_nb_bytes);

/**
 * Reads some bytes from the given data buffer, this function is used in Big Endian cpus.
 * @param p_buffer      pointer the data buffer to read data from.
 * @param p_value       pointer to the value that will store the data.
 * @param p_nb_bytes    the nb bytes to read.
 * @return              the number of bytes read or -1 if an error occurred.
 */
void ci_read_bytes_BE(const CI_BYTE * p_buffer, CI_UINT32 * p_value,
                       CI_UINT32 p_nb_bytes);

/**
 * Write some bytes to the given data buffer, this function is used in Little Endian cpus.
 * @param p_buffer      pointer the data buffer to write data to.
 * @param p_value       the value to write
 * @param p_nb_bytes    the number of bytes to write
 * @return              the number of bytes written or -1 if an error occurred
*/
void ci_write_bytes_LE(CI_BYTE * p_buffer, CI_UINT32 p_value,
                        CI_UINT32 p_nb_bytes);

/**
 * Reads some bytes from the given data buffer, this function is used in Little Endian cpus.
 * @param p_buffer      pointer the data buffer to read data from.
 * @param p_value       pointer to the value that will store the data.
 * @param p_nb_bytes    the nb bytes to read.
 * @return              the number of bytes read or -1 if an error occurred.
 */
void ci_read_bytes_LE(const CI_BYTE * p_buffer, CI_UINT32 * p_value,
                       CI_UINT32 p_nb_bytes);


/**
 * Write some bytes to the given data buffer, this function is used in Little Endian cpus.
 * @param p_buffer      pointer the data buffer to write data to.
 * @param p_value       the value to write
 */
void ci_write_double_LE(CI_BYTE * p_buffer, CI_FLOAT64 p_value);

/***
 * Write some bytes to the given data buffer, this function is used in Big Endian cpus.
 * @param p_buffer      pointer the data buffer to write data to.
 * @param p_value       the value to write
 */
void ci_write_double_BE(CI_BYTE * p_buffer, CI_FLOAT64 p_value);

/**
 * Reads some bytes from the given data buffer, this function is used in Little Endian cpus.
 * @param p_buffer      pointer the data buffer to read data from.
 * @param p_value       pointer to the value that will store the data.
 */
void ci_read_double_LE(const CI_BYTE * p_buffer, CI_FLOAT64 * p_value);

/**
 * Reads some bytes from the given data buffer, this function is used in Big Endian cpus.
 * @param p_buffer      pointer the data buffer to read data from.
 * @param p_value       pointer to the value that will store the data.
 */
void ci_read_double_BE(const CI_BYTE * p_buffer, CI_FLOAT64 * p_value);

/**
 * Reads some bytes from the given data buffer, this function is used in Little Endian cpus.
 * @param p_buffer      pointer the data buffer to read data from.
 * @param p_value       pointer to the value that will store the data.
 */
void ci_read_float_LE(const CI_BYTE * p_buffer, CI_FLOAT32 * p_value);

/**
 * Reads some bytes from the given data buffer, this function is used in Big Endian cpus.
 * @param p_buffer      pointer the data buffer to read data from.
 * @param p_value       pointer to the value that will store the data.
 */
void ci_read_float_BE(const CI_BYTE * p_buffer, CI_FLOAT32 * p_value);

/**
 * Write some bytes to the given data buffer, this function is used in Little Endian cpus.
 * @param p_buffer      pointer the data buffer to write data to.
 * @param p_value       the value to write
 */
void ci_write_float_LE(CI_BYTE * p_buffer, CI_FLOAT32 p_value);

/***
 * Write some bytes to the given data buffer, this function is used in Big Endian cpus.
 * @param p_buffer      pointer the data buffer to write data to.
 * @param p_value       the value to write
 */
void ci_write_float_BE(CI_BYTE * p_buffer, CI_FLOAT32 p_value);

/**
 * Reads some bytes from the stream.
 * @param       p_stream    the stream to read data from.
 * @param       p_buffer    pointer to the data buffer that will receive the data.
 * @param       p_size      number of bytes to read.
 * @param       p_event_mgr the user event manager to be notified of special events.
 * @return      the number of bytes read, or -1 if an error occurred or if the stream is at the end.
 */
CI_SIZE_T ci_stream_read_data(ci_stream_private_t * p_stream,
                                CI_BYTE * p_buffer, CI_SIZE_T p_size, struct ci_event_mgr * p_event_mgr);

/**
 * Writes some bytes to the stream.
 * @param       p_stream    the stream to write data to.
 * @param       p_buffer    pointer to the data buffer holds the data to be writtent.
 * @param       p_size      number of bytes to write.
 * @param       p_event_mgr the user event manager to be notified of special events.
 * @return      the number of bytes writtent, or -1 if an error occurred.
 */
CI_SIZE_T ci_stream_write_data(ci_stream_private_t * p_stream,
                                 const CI_BYTE * p_buffer, CI_SIZE_T p_size,
                                 struct ci_event_mgr * p_event_mgr);

/**
 * Writes the content of the stream buffer to the stream.
 * @param       p_stream    the stream to write data to.
 * @param       p_event_mgr the user event manager to be notified of special events.
 * @return      true if the data could be flushed, false else.
 */
CI_BOOL ci_stream_flush(ci_stream_private_t * p_stream,
                          struct ci_event_mgr * p_event_mgr);

/**
 * Skips a number of bytes from the stream.
 * @param       p_stream    the stream to skip data from.
 * @param       p_size      the number of bytes to skip.
 * @param       p_event_mgr the user event manager to be notified of special events.
 * @return      the number of bytes skipped, or -1 if an error occurred.
 */
CI_OFF_T ci_stream_skip(ci_stream_private_t * p_stream, CI_OFF_T p_size,
                          struct ci_event_mgr * p_event_mgr);

/**
 * Tells the byte offset on the stream (similar to ftell).
 *
 * @param       p_stream    the stream to get the information from.
 *
 * @return      the current position o fthe stream.
 */
CI_OFF_T ci_stream_tell(const ci_stream_private_t * p_stream);


/**
 * Get the number of bytes left before the end of the stream (similar to cio_numbytesleft).
 *
 * @param       p_stream    the stream to get the information from.
 *
 * @return      Number of bytes left before the end of the stream.
 */
CI_OFF_T ci_stream_get_number_byte_left(const ci_stream_private_t *
        p_stream);

/**
 * Skips a number of bytes from the stream.
 * @param       p_stream    the stream to skip data from.
 * @param       p_size      the number of bytes to skip.
 * @param       p_event_mgr the user event manager to be notified of special events.
 * @return      the number of bytes skipped, or -1 if an error occurred.
 */
CI_OFF_T ci_stream_write_skip(ci_stream_private_t * p_stream,
                                CI_OFF_T p_size, struct ci_event_mgr * p_event_mgr);

/**
 * Skips a number of bytes from the stream.
 * @param       p_stream    the stream to skip data from.
 * @param       p_size      the number of bytes to skip.
 * @param       p_event_mgr the user event manager to be notified of special events.
 * @return      the number of bytes skipped, or -1 if an error occurred.
 */
CI_OFF_T ci_stream_read_skip(ci_stream_private_t * p_stream,
                               CI_OFF_T p_size, struct ci_event_mgr * p_event_mgr);

/**
 * Skips a number of bytes from the stream.
 * @param       p_stream    the stream to skip data from.
 * @param       p_size      the number of bytes to skip.
 * @param       p_event_mgr the user event manager to be notified of special events.
 * @return      CI_TRUE if success, or CI_FALSE if an error occurred.
 */
CI_BOOL ci_stream_read_seek(ci_stream_private_t * p_stream, CI_OFF_T p_size,
                              struct ci_event_mgr * p_event_mgr);

/**
 * Skips a number of bytes from the stream.
 * @param       p_stream    the stream to skip data from.
 * @param       p_size      the number of bytes to skip.
 * @param       p_event_mgr the user event manager to be notified of special events.
 * @return      the number of bytes skipped, or -1 if an error occurred.
 */
CI_BOOL ci_stream_write_seek(ci_stream_private_t * p_stream,
                               CI_OFF_T p_size, struct ci_event_mgr * p_event_mgr);

/**
 * Seeks a number of bytes from the stream.
 * @param       p_stream    the stream to skip data from.
 * @param       p_size      the number of bytes to skip.
 * @param       p_event_mgr the user event manager to be notified of special events.
 * @return      true if the stream is seekable.
 */
CI_BOOL ci_stream_seek(ci_stream_private_t * p_stream, CI_OFF_T p_size,
                         struct ci_event_mgr * p_event_mgr);

/**
 * Tells if the given stream is seekable.
 */
CI_BOOL ci_stream_has_seek(const ci_stream_private_t * p_stream);

/**
 * FIXME DOC.
 */
CI_SIZE_T ci_stream_default_read(void * p_buffer, CI_SIZE_T p_nb_bytes,
                                   void * p_user_data);

/**
 * FIXME DOC.
 */
CI_SIZE_T ci_stream_default_write(void * p_buffer, CI_SIZE_T p_nb_bytes,
                                    void * p_user_data);

/**
 * FIXME DOC.
 */
CI_OFF_T ci_stream_default_skip(CI_OFF_T p_nb_bytes, void * p_user_data);

/**
 * FIXME DOC.
 */
CI_BOOL ci_stream_default_seek(CI_OFF_T p_nb_bytes, void * p_user_data);

/* ----------------------------------------------------------------------- */
/*@}*/

/*@}*/


#endif /* CI_CIO_H */

