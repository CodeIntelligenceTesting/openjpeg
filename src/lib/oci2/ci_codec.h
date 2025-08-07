/*
 * The copyright in this software is being made available under the 2-clauses
 * BSD License, included below. This software may be subject to other third
 * party and contributor rights, including patent rights, and no such rights
 * are granted under this license.
 *
 * Copyright (c) 2002-2014, Universite catholique de Louvain (UCL), Belgium
 * Copyright (c) 2002-2014, Professor Benoit Macq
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
#ifndef CI_CODEC_H
#define CI_CODEC_H
/**
@file ci_codec.h
*/


/**
 * Main codec handler used for compression or decompression.
 */
typedef struct ci_codec_private {
    /** FIXME DOC */
    union {
        /**
         * Decompression handler.
         */
        struct ci_decompression {
            /** Main header reading function handler */
            CI_BOOL(*ci_read_header)(struct ci_stream_private * cio,
                                       void * p_codec,
                                       ci_image_t **p_image,
                                       struct ci_event_mgr * p_manager);

            /** Decoding function */
            CI_BOOL(*ci_decode)(void * p_codec,
                                  struct ci_stream_private * p_cio,
                                  ci_image_t * p_image,
                                  struct ci_event_mgr * p_manager);

            /** FIXME DOC */
            CI_BOOL(*ci_read_tile_header)(void * p_codec,
                                            CI_UINT32 * p_tile_index,
                                            CI_UINT32 * p_data_size,
                                            CI_INT32 * p_tile_x0,
                                            CI_INT32 * p_tile_y0,
                                            CI_INT32 * p_tile_x1,
                                            CI_INT32 * p_tile_y1,
                                            CI_UINT32 * p_nb_comps,
                                            CI_BOOL * p_should_go_on,
                                            struct ci_stream_private * p_cio,
                                            struct ci_event_mgr * p_manager);

            /** FIXME DOC */
            CI_BOOL(*ci_decode_tile_data)(void * p_codec,
                                            CI_UINT32 p_tile_index,
                                            CI_BYTE * p_data,
                                            CI_UINT32 p_data_size,
                                            struct ci_stream_private * p_cio,
                                            struct ci_event_mgr * p_manager);

            /** Reading function used after codestream if necessary */
            CI_BOOL(* ci_end_decompress)(void *p_codec,
                                           struct ci_stream_private * cio,
                                           struct ci_event_mgr * p_manager);

            /** Codec destroy function handler */
            void (*ci_destroy)(void * p_codec);

            /** Setup decoder function handler */
            void (*ci_setup_decoder)(void * p_codec, ci_dparameters_t * p_param);

            /** Strict mode function handler */
            void (*ci_decoder_set_strict_mode)(void * p_codec, CI_BOOL strict);

            /** Set decode area function handler */
            CI_BOOL(*ci_set_decode_area)(void * p_codec,
                                           ci_image_t * p_image,
                                           CI_INT32 p_start_x,
                                           CI_INT32 p_end_x,
                                           CI_INT32 p_start_y,
                                           CI_INT32 p_end_y,
                                           struct ci_event_mgr * p_manager);

            /** Get tile function */
            CI_BOOL(*ci_get_decoded_tile)(void *p_codec,
                                            ci_stream_private_t * p_cio,
                                            ci_image_t *p_image,
                                            struct ci_event_mgr * p_manager,
                                            CI_UINT32 tile_index);

            /** Set the decoded resolution factor */
            CI_BOOL(*ci_set_decoded_resolution_factor)(void * p_codec,
                    CI_UINT32 res_factor,
                    ci_event_mgr_t * p_manager);

            /** Set the decoded components */
            CI_BOOL(*ci_set_decoded_components)(void * p_codec,
                                                  CI_UINT32 num_comps,
                                                  const CI_UINT32* comps_indices,
                                                  ci_event_mgr_t * p_manager);
        } m_decompression;

        /**
         * Compression handler. FIXME DOC
         */
        struct ci_compression {
            CI_BOOL(* ci_start_compress)(void *p_codec,
                                           struct ci_stream_private * cio,
                                           struct ci_image * p_image,
                                           struct ci_event_mgr * p_manager);

            CI_BOOL(* ci_encode)(void * p_codec,
                                   struct ci_stream_private *p_cio,
                                   struct ci_event_mgr * p_manager);

            CI_BOOL(* ci_write_tile)(void * p_codec,
                                       CI_UINT32 p_tile_index,
                                       CI_BYTE * p_data,
                                       CI_UINT32 p_data_size,
                                       struct ci_stream_private * p_cio,
                                       struct ci_event_mgr * p_manager);

            CI_BOOL(* ci_end_compress)(void * p_codec,
                                         struct ci_stream_private * p_cio,
                                         struct ci_event_mgr * p_manager);

            void (* ci_destroy)(void * p_codec);

            CI_BOOL(* ci_setup_encoder)(void * p_codec,
                                          ci_cparameters_t * p_param,
                                          struct ci_image * p_image,
                                          struct ci_event_mgr * p_manager);

            CI_BOOL(* ci_encoder_set_extra_options)(void * p_codec,
                    const char* const* p_options,
                    struct ci_event_mgr * p_manager);

        } m_compression;
    } m_codec_data;
    /** FIXME DOC*/
    void * m_codec;
    /** Event handler */
    ci_event_mgr_t m_event_mgr;
    /** Flag to indicate if the codec is used to decode or encode*/
    CI_BOOL is_decompressor;
    void (*ci_dump_codec)(void * p_codec, CI_INT32 info_flag,
                           FILE* output_stream);
    ci_codestream_info_v2_t* (*ci_get_codec_info)(void* p_codec);
    ci_codestream_index_t* (*ci_get_codec_index)(void* p_codec);

    /** Set number of threads */
    CI_BOOL(*ci_set_threads)(void * p_codec, CI_UINT32 num_threads);
}
ci_codec_private_t;


#endif /* CI_CODEC_H */

