/*
 * The copyright in this software is being made available under the 2-clauses
 * BSD License, included below. This software may be subject to other third
 * party and contributor rights, including patent rights, and no such rights
 * are granted under this license.
 *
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

#ifdef _WIN32
#include <windows.h>
#endif /* _WIN32 */

#include "ci_includes.h"


/* ---------------------------------------------------------------------- */
/* Functions to set the message handlers */

CI_BOOL CI_CALLCONV ci_set_info_handler(ci_codec_t * p_codec,
        ci_msg_callback p_callback,
        void * p_user_data)
{
    ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;
    if (! l_codec) {
        return CI_FALSE;
    }

    l_codec->m_event_mgr.info_handler = p_callback;
    l_codec->m_event_mgr.m_info_data = p_user_data;

    return CI_TRUE;
}

CI_BOOL CI_CALLCONV ci_set_warning_handler(ci_codec_t * p_codec,
        ci_msg_callback p_callback,
        void * p_user_data)
{
    ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;
    if (! l_codec) {
        return CI_FALSE;
    }

    l_codec->m_event_mgr.warning_handler = p_callback;
    l_codec->m_event_mgr.m_warning_data = p_user_data;

    return CI_TRUE;
}

CI_BOOL CI_CALLCONV ci_set_error_handler(ci_codec_t * p_codec,
        ci_msg_callback p_callback,
        void * p_user_data)
{
    ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;
    if (! l_codec) {
        return CI_FALSE;
    }

    l_codec->m_event_mgr.error_handler = p_callback;
    l_codec->m_event_mgr.m_error_data = p_user_data;

    return CI_TRUE;
}

/* ---------------------------------------------------------------------- */

static CI_SIZE_T ci_read_from_file(void * p_buffer, CI_SIZE_T p_nb_bytes,
                                     void * p_user_data)
{
    FILE* p_file = (FILE*)p_user_data;
    CI_SIZE_T l_nb_read = fread(p_buffer, 1, p_nb_bytes, (FILE*)p_file);
    return l_nb_read ? l_nb_read : (CI_SIZE_T) - 1;
}

static CI_UINT64 ci_get_data_length_from_file(void * p_user_data)
{
    FILE* p_file = (FILE*)p_user_data;
    CI_OFF_T file_length = 0;

    CI_FSEEK(p_file, 0, SEEK_END);
    file_length = (CI_OFF_T)CI_FTELL(p_file);
    CI_FSEEK(p_file, 0, SEEK_SET);

    return (CI_UINT64)file_length;
}

static CI_SIZE_T ci_write_from_file(void * p_buffer, CI_SIZE_T p_nb_bytes,
                                      void * p_user_data)
{
    FILE* p_file = (FILE*)p_user_data;
    return fwrite(p_buffer, 1, p_nb_bytes, p_file);
}

static CI_OFF_T ci_skip_from_file(CI_OFF_T p_nb_bytes, void * p_user_data)
{
    FILE* p_file = (FILE*)p_user_data;
    if (CI_FSEEK(p_file, p_nb_bytes, SEEK_CUR)) {
        return -1;
    }

    return p_nb_bytes;
}

static CI_BOOL ci_seek_from_file(CI_OFF_T p_nb_bytes, void * p_user_data)
{
    FILE* p_file = (FILE*)p_user_data;
    if (CI_FSEEK(p_file, p_nb_bytes, SEEK_SET)) {
        return CI_FALSE;
    }

    return CI_TRUE;
}

static void ci_close_from_file(void* p_user_data)
{
    FILE* p_file = (FILE*)p_user_data;
    fclose(p_file);
}

/* ---------------------------------------------------------------------- */
#ifdef _WIN32
#ifndef CI_STATIC

/* declaration to avoid warning: no previous prototype for 'DllMain' */
BOOL APIENTRY
DllMain(HINSTANCE hModule, DWORD ul_reason_for_call, LPVOID lpReserved);

BOOL APIENTRY
DllMain(HINSTANCE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{

    CI_ARG_NOT_USED(lpReserved);
    CI_ARG_NOT_USED(hModule);

    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH :
        break;
    case DLL_PROCESS_DETACH :
        break;
    case DLL_THREAD_ATTACH :
    case DLL_THREAD_DETACH :
        break;
    }

    return TRUE;
}
#endif /* CI_STATIC */
#endif /* _WIN32 */

/* ---------------------------------------------------------------------- */

const char* CI_CALLCONV ci_version(void)
{
    return CI_PACKAGE_VERSION;
}

/* ---------------------------------------------------------------------- */
/* DECOMPRESSION FUNCTIONS*/

ci_codec_t* CI_CALLCONV ci_create_decompress(CI_CODEC_FORMAT p_format)
{
    ci_codec_private_t *l_codec = 00;

    l_codec = (ci_codec_private_t*) ci_calloc(1, sizeof(ci_codec_private_t));
    if (!l_codec) {
        return 00;
    }

    l_codec->is_decompressor = 1;

    switch (p_format) {
    case CI_CODEC_J2K:
        l_codec->ci_dump_codec = (void (*)(void*, CI_INT32, FILE*)) j2k_dump;

        l_codec->ci_get_codec_info = (ci_codestream_info_v2_t* (*)(
                                           void*)) j2k_get_cstr_info;

        l_codec->ci_get_codec_index = (ci_codestream_index_t* (*)(
                                            void*)) j2k_get_cstr_index;

        l_codec->m_codec_data.m_decompression.ci_decode =
            (CI_BOOL(*)(void *,
                         struct ci_stream_private *,
                         ci_image_t*, struct ci_event_mgr *)) ci_j2k_decode;

        l_codec->m_codec_data.m_decompression.ci_end_decompress =
            (CI_BOOL(*)(void *,
                         struct ci_stream_private *,
                         struct ci_event_mgr *)) ci_j2k_end_decompress;

        l_codec->m_codec_data.m_decompression.ci_read_header =
            (CI_BOOL(*)(struct ci_stream_private *,
                         void *,
                         ci_image_t **,
                         struct ci_event_mgr *)) ci_j2k_read_header;

        l_codec->m_codec_data.m_decompression.ci_destroy =
            (void (*)(void *))ci_j2k_destroy;

        l_codec->m_codec_data.m_decompression.ci_setup_decoder =
            (void (*)(void *, ci_dparameters_t *)) ci_j2k_setup_decoder;

        l_codec->m_codec_data.m_decompression.ci_decoder_set_strict_mode =
            (void (*)(void *, CI_BOOL)) ci_j2k_decoder_set_strict_mode;


        l_codec->m_codec_data.m_decompression.ci_read_tile_header =
            (CI_BOOL(*)(void *,
                         CI_UINT32*,
                         CI_UINT32*,
                         CI_INT32*, CI_INT32*,
                         CI_INT32*, CI_INT32*,
                         CI_UINT32*,
                         CI_BOOL*,
                         struct ci_stream_private *,
                         struct ci_event_mgr *)) ci_j2k_read_tile_header;

        l_codec->m_codec_data.m_decompression.ci_decode_tile_data =
            (CI_BOOL(*)(void *,
                         CI_UINT32,
                         CI_BYTE*,
                         CI_UINT32,
                         struct ci_stream_private *,
                         struct ci_event_mgr *)) ci_j2k_decode_tile;

        l_codec->m_codec_data.m_decompression.ci_set_decode_area =
            (CI_BOOL(*)(void *,
                         ci_image_t*,
                         CI_INT32, CI_INT32, CI_INT32, CI_INT32,
                         struct ci_event_mgr *)) ci_j2k_set_decode_area;

        l_codec->m_codec_data.m_decompression.ci_get_decoded_tile =
            (CI_BOOL(*)(void *p_codec,
                         ci_stream_private_t *p_cio,
                         ci_image_t *p_image,
                         struct ci_event_mgr * p_manager,
                         CI_UINT32 tile_index)) ci_j2k_get_tile;

        l_codec->m_codec_data.m_decompression.ci_set_decoded_resolution_factor =
            (CI_BOOL(*)(void * p_codec,
                         CI_UINT32 res_factor,
                         struct ci_event_mgr * p_manager)) ci_j2k_set_decoded_resolution_factor;

        l_codec->m_codec_data.m_decompression.ci_set_decoded_components =
            (CI_BOOL(*)(void * p_codec,
                         CI_UINT32 numcomps,
                         const CI_UINT32 * comps_indices,
                         struct ci_event_mgr * p_manager)) ci_j2k_set_decoded_components;

        l_codec->ci_set_threads =
            (CI_BOOL(*)(void * p_codec, CI_UINT32 num_threads)) ci_j2k_set_threads;

        l_codec->m_codec = ci_j2k_create_decompress();

        if (! l_codec->m_codec) {
            ci_free(l_codec);
            return NULL;
        }

        break;

    case CI_CODEC_JP2:
        /* get a JP2 decoder handle */
        l_codec->ci_dump_codec = (void (*)(void*, CI_INT32, FILE*)) jp2_dump;

        l_codec->ci_get_codec_info = (ci_codestream_info_v2_t* (*)(
                                           void*)) jp2_get_cstr_info;

        l_codec->ci_get_codec_index = (ci_codestream_index_t* (*)(
                                            void*)) jp2_get_cstr_index;

        l_codec->m_codec_data.m_decompression.ci_decode =
            (CI_BOOL(*)(void *,
                         struct ci_stream_private *,
                         ci_image_t*,
                         struct ci_event_mgr *)) ci_jp2_decode;

        l_codec->m_codec_data.m_decompression.ci_end_decompress =
            (CI_BOOL(*)(void *,
                         struct ci_stream_private *,
                         struct ci_event_mgr *)) ci_jp2_end_decompress;

        l_codec->m_codec_data.m_decompression.ci_read_header =
            (CI_BOOL(*)(struct ci_stream_private *,
                         void *,
                         ci_image_t **,
                         struct ci_event_mgr *)) ci_jp2_read_header;

        l_codec->m_codec_data.m_decompression.ci_read_tile_header =
            (CI_BOOL(*)(void *,
                         CI_UINT32*,
                         CI_UINT32*,
                         CI_INT32*,
                         CI_INT32*,
                         CI_INT32 *,
                         CI_INT32 *,
                         CI_UINT32 *,
                         CI_BOOL *,
                         struct ci_stream_private *,
                         struct ci_event_mgr *)) ci_jp2_read_tile_header;

        l_codec->m_codec_data.m_decompression.ci_decode_tile_data =
            (CI_BOOL(*)(void *,
                         CI_UINT32, CI_BYTE*, CI_UINT32,
                         struct ci_stream_private *,
                         struct ci_event_mgr *)) ci_jp2_decode_tile;

        l_codec->m_codec_data.m_decompression.ci_destroy = (void (*)(
                    void *))ci_jp2_destroy;

        l_codec->m_codec_data.m_decompression.ci_setup_decoder =
            (void (*)(void *, ci_dparameters_t *)) ci_jp2_setup_decoder;

        l_codec->m_codec_data.m_decompression.ci_decoder_set_strict_mode =
            (void (*)(void *, CI_BOOL)) ci_jp2_decoder_set_strict_mode;

        l_codec->m_codec_data.m_decompression.ci_set_decode_area =
            (CI_BOOL(*)(void *,
                         ci_image_t*,
                         CI_INT32, CI_INT32, CI_INT32, CI_INT32,
                         struct ci_event_mgr *)) ci_jp2_set_decode_area;

        l_codec->m_codec_data.m_decompression.ci_get_decoded_tile =
            (CI_BOOL(*)(void *p_codec,
                         ci_stream_private_t *p_cio,
                         ci_image_t *p_image,
                         struct ci_event_mgr * p_manager,
                         CI_UINT32 tile_index)) ci_jp2_get_tile;

        l_codec->m_codec_data.m_decompression.ci_set_decoded_resolution_factor =
            (CI_BOOL(*)(void * p_codec,
                         CI_UINT32 res_factor,
                         ci_event_mgr_t * p_manager)) ci_jp2_set_decoded_resolution_factor;

        l_codec->m_codec_data.m_decompression.ci_set_decoded_components =
            (CI_BOOL(*)(void * p_codec,
                         CI_UINT32 numcomps,
                         const CI_UINT32 * comps_indices,
                         struct ci_event_mgr * p_manager)) ci_jp2_set_decoded_components;

        l_codec->ci_set_threads =
            (CI_BOOL(*)(void * p_codec, CI_UINT32 num_threads)) ci_jp2_set_threads;

        l_codec->m_codec = ci_jp2_create(CI_TRUE);

        if (! l_codec->m_codec) {
            ci_free(l_codec);
            return 00;
        }

        break;
    case CI_CODEC_UNKNOWN:
    case CI_CODEC_JPT:
    default:
        ci_free(l_codec);
        return 00;
    }

    ci_set_default_event_handler(&(l_codec->m_event_mgr));
    return (ci_codec_t*) l_codec;
}

void CI_CALLCONV ci_set_default_decoder_parameters(ci_dparameters_t
        *parameters)
{
    if (parameters) {
        memset(parameters, 0, sizeof(ci_dparameters_t));
        /* default decoding parameters */
        parameters->cp_layer = 0;
        parameters->cp_reduce = 0;

        parameters->decod_format = -1;
        parameters->cod_format = -1;
        parameters->flags = 0;
        /* UniPG>> */
#ifdef USE_JPWL
        parameters->jpwl_correct = CI_FALSE;
        parameters->jpwl_exp_comps = JPWL_EXPECTED_COMPONENTS;
        parameters->jpwl_max_tiles = JPWL_MAXIMUM_TILES;
#endif /* USE_JPWL */
        /* <<UniPG */
    }
}


CI_BOOL CI_CALLCONV ci_codec_set_threads(ci_codec_t *p_codec,
        int num_threads)
{
    if (p_codec && (num_threads >= 0)) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;

        return l_codec->ci_set_threads(l_codec->m_codec, (CI_UINT32)num_threads);
    }
    return CI_FALSE;
}

CI_BOOL CI_CALLCONV ci_setup_decoder(ci_codec_t *p_codec,
                                        ci_dparameters_t *parameters
                                       )
{
    if (p_codec && parameters) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;

        if (! l_codec->is_decompressor) {
            ci_event_msg(&(l_codec->m_event_mgr), EVT_ERROR,
                          "Codec provided to the ci_setup_decoder function is not a decompressor handler.\n");
            return CI_FALSE;
        }

        l_codec->m_codec_data.m_decompression.ci_setup_decoder(l_codec->m_codec,
                parameters);
        return CI_TRUE;
    }
    return CI_FALSE;
}

CI_BOOL CI_CALLCONV ci_decoder_set_strict_mode(ci_codec_t *p_codec,
        CI_BOOL strict)
{
    if (p_codec) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;

        if (! l_codec->is_decompressor) {
            ci_event_msg(&(l_codec->m_event_mgr), EVT_ERROR,
                          "Codec provided to the ci_decoder_set_strict_mode function is not a decompressor handler.\n");
            return CI_FALSE;
        }

        l_codec->m_codec_data.m_decompression.ci_decoder_set_strict_mode(
            l_codec->m_codec,
            strict);
        return CI_TRUE;
    }
    return CI_FALSE;
}

CI_BOOL CI_CALLCONV ci_read_header(ci_stream_t *p_stream,
                                      ci_codec_t *p_codec,
                                      ci_image_t **p_image)
{
    if (p_codec && p_stream) {
        ci_codec_private_t* l_codec = (ci_codec_private_t*) p_codec;
        ci_stream_private_t* l_stream = (ci_stream_private_t*) p_stream;

        if (! l_codec->is_decompressor) {
            ci_event_msg(&(l_codec->m_event_mgr), EVT_ERROR,
                          "Codec provided to the ci_read_header function is not a decompressor handler.\n");
            return CI_FALSE;
        }

        return l_codec->m_codec_data.m_decompression.ci_read_header(l_stream,
                l_codec->m_codec,
                p_image,
                &(l_codec->m_event_mgr));
    }

    return CI_FALSE;
}


CI_BOOL CI_CALLCONV ci_set_decoded_components(ci_codec_t *p_codec,
        CI_UINT32 numcomps,
        const CI_UINT32* comps_indices,
        CI_BOOL apply_color_transforms)
{
    if (p_codec) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;

        if (! l_codec->is_decompressor) {
            ci_event_msg(&(l_codec->m_event_mgr), EVT_ERROR,
                          "Codec provided to the ci_set_decoded_components function is not a decompressor handler.\n");
            return CI_FALSE;
        }

        if (apply_color_transforms) {
            ci_event_msg(&(l_codec->m_event_mgr), EVT_ERROR,
                          "apply_color_transforms = CI_TRUE is not supported.\n");
            return CI_FALSE;
        }

        return  l_codec->m_codec_data.m_decompression.ci_set_decoded_components(
                    l_codec->m_codec,
                    numcomps,
                    comps_indices,
                    &(l_codec->m_event_mgr));
    }
    return CI_FALSE;
}

CI_BOOL CI_CALLCONV ci_decode(ci_codec_t *p_codec,
                                 ci_stream_t *p_stream,
                                 ci_image_t* p_image)
{
    if (p_codec && p_stream) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;
        ci_stream_private_t * l_stream = (ci_stream_private_t *) p_stream;

        if (! l_codec->is_decompressor) {
            return CI_FALSE;
        }

        return l_codec->m_codec_data.m_decompression.ci_decode(l_codec->m_codec,
                l_stream,
                p_image,
                &(l_codec->m_event_mgr));
    }

    return CI_FALSE;
}

CI_BOOL CI_CALLCONV ci_set_decode_area(ci_codec_t *p_codec,
        ci_image_t* p_image,
        CI_INT32 p_start_x, CI_INT32 p_start_y,
        CI_INT32 p_end_x, CI_INT32 p_end_y
                                         )
{
    if (p_codec) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;

        if (! l_codec->is_decompressor) {
            return CI_FALSE;
        }

        return  l_codec->m_codec_data.m_decompression.ci_set_decode_area(
                    l_codec->m_codec,
                    p_image,
                    p_start_x, p_start_y,
                    p_end_x, p_end_y,
                    &(l_codec->m_event_mgr));
    }
    return CI_FALSE;
}

CI_BOOL CI_CALLCONV ci_read_tile_header(ci_codec_t *p_codec,
        ci_stream_t * p_stream,
        CI_UINT32 * p_tile_index,
        CI_UINT32 * p_data_size,
        CI_INT32 * p_tile_x0, CI_INT32 * p_tile_y0,
        CI_INT32 * p_tile_x1, CI_INT32 * p_tile_y1,
        CI_UINT32 * p_nb_comps,
        CI_BOOL * p_should_go_on)
{
    if (p_codec && p_stream && p_data_size && p_tile_index) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;
        ci_stream_private_t * l_stream = (ci_stream_private_t *) p_stream;

        if (! l_codec->is_decompressor) {
            return CI_FALSE;
        }

        return l_codec->m_codec_data.m_decompression.ci_read_tile_header(
                   l_codec->m_codec,
                   p_tile_index,
                   p_data_size,
                   p_tile_x0, p_tile_y0,
                   p_tile_x1, p_tile_y1,
                   p_nb_comps,
                   p_should_go_on,
                   l_stream,
                   &(l_codec->m_event_mgr));
    }
    return CI_FALSE;
}

CI_BOOL CI_CALLCONV ci_decode_tile_data(ci_codec_t *p_codec,
        CI_UINT32 p_tile_index,
        CI_BYTE * p_data,
        CI_UINT32 p_data_size,
        ci_stream_t *p_stream
                                          )
{
    if (p_codec && p_data && p_stream) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;
        ci_stream_private_t * l_stream = (ci_stream_private_t *) p_stream;

        if (! l_codec->is_decompressor) {
            return CI_FALSE;
        }

        return l_codec->m_codec_data.m_decompression.ci_decode_tile_data(
                   l_codec->m_codec,
                   p_tile_index,
                   p_data,
                   p_data_size,
                   l_stream,
                   &(l_codec->m_event_mgr));
    }
    return CI_FALSE;
}

CI_BOOL CI_CALLCONV ci_get_decoded_tile(ci_codec_t *p_codec,
        ci_stream_t *p_stream,
        ci_image_t *p_image,
        CI_UINT32 tile_index)
{
    if (p_codec && p_stream) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;
        ci_stream_private_t * l_stream = (ci_stream_private_t *) p_stream;

        if (! l_codec->is_decompressor) {
            return CI_FALSE;
        }

        return l_codec->m_codec_data.m_decompression.ci_get_decoded_tile(
                   l_codec->m_codec,
                   l_stream,
                   p_image,
                   &(l_codec->m_event_mgr),
                   tile_index);
    }

    return CI_FALSE;
}

CI_BOOL CI_CALLCONV ci_set_decoded_resolution_factor(ci_codec_t *p_codec,
        CI_UINT32 res_factor)
{
    ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;

    if (!l_codec) {
        return CI_FALSE;
    }

    return l_codec->m_codec_data.m_decompression.ci_set_decoded_resolution_factor(
               l_codec->m_codec,
               res_factor,
               &(l_codec->m_event_mgr));
}

/* ---------------------------------------------------------------------- */
/* COMPRESSION FUNCTIONS*/

ci_codec_t* CI_CALLCONV ci_create_compress(CI_CODEC_FORMAT p_format)
{
    ci_codec_private_t *l_codec = 00;

    l_codec = (ci_codec_private_t*)ci_calloc(1, sizeof(ci_codec_private_t));
    if (!l_codec) {
        return 00;
    }

    l_codec->is_decompressor = 0;

    switch (p_format) {
    case CI_CODEC_J2K:
        l_codec->m_codec_data.m_compression.ci_encode = (CI_BOOL(*)(void *,
                struct ci_stream_private *,
                struct ci_event_mgr *)) ci_j2k_encode;

        l_codec->m_codec_data.m_compression.ci_end_compress = (CI_BOOL(*)(void *,
                struct ci_stream_private *,
                struct ci_event_mgr *)) ci_j2k_end_compress;

        l_codec->m_codec_data.m_compression.ci_start_compress = (CI_BOOL(*)(void *,
                struct ci_stream_private *,
                struct ci_image *,
                struct ci_event_mgr *)) ci_j2k_start_compress;

        l_codec->m_codec_data.m_compression.ci_write_tile = (CI_BOOL(*)(void *,
                CI_UINT32,
                CI_BYTE*,
                CI_UINT32,
                struct ci_stream_private *,
                struct ci_event_mgr *)) ci_j2k_write_tile;

        l_codec->m_codec_data.m_compression.ci_destroy = (void (*)(
                    void *)) ci_j2k_destroy;

        l_codec->m_codec_data.m_compression.ci_setup_encoder = (CI_BOOL(*)(void *,
                ci_cparameters_t *,
                struct ci_image *,
                struct ci_event_mgr *)) ci_j2k_setup_encoder;

        l_codec->m_codec_data.m_compression.ci_encoder_set_extra_options = (CI_BOOL(
                    *)(void *,
                       const char* const*,
                       struct ci_event_mgr *)) ci_j2k_encoder_set_extra_options;

        l_codec->ci_set_threads =
            (CI_BOOL(*)(void * p_codec, CI_UINT32 num_threads)) ci_j2k_set_threads;

        l_codec->m_codec = ci_j2k_create_compress();
        if (! l_codec->m_codec) {
            ci_free(l_codec);
            return 00;
        }

        break;

    case CI_CODEC_JP2:
        /* get a JP2 decoder handle */
        l_codec->m_codec_data.m_compression.ci_encode = (CI_BOOL(*)(void *,
                struct ci_stream_private *,
                struct ci_event_mgr *)) ci_jp2_encode;

        l_codec->m_codec_data.m_compression.ci_end_compress = (CI_BOOL(*)(void *,
                struct ci_stream_private *,
                struct ci_event_mgr *)) ci_jp2_end_compress;

        l_codec->m_codec_data.m_compression.ci_start_compress = (CI_BOOL(*)(void *,
                struct ci_stream_private *,
                struct ci_image *,
                struct ci_event_mgr *))  ci_jp2_start_compress;

        l_codec->m_codec_data.m_compression.ci_write_tile = (CI_BOOL(*)(void *,
                CI_UINT32,
                CI_BYTE*,
                CI_UINT32,
                struct ci_stream_private *,
                struct ci_event_mgr *)) ci_jp2_write_tile;

        l_codec->m_codec_data.m_compression.ci_destroy = (void (*)(
                    void *)) ci_jp2_destroy;

        l_codec->m_codec_data.m_compression.ci_setup_encoder = (CI_BOOL(*)(void *,
                ci_cparameters_t *,
                struct ci_image *,
                struct ci_event_mgr *)) ci_jp2_setup_encoder;

        l_codec->m_codec_data.m_compression.ci_encoder_set_extra_options = (CI_BOOL(
                    *)(void *,
                       const char* const*,
                       struct ci_event_mgr *)) ci_jp2_encoder_set_extra_options;

        l_codec->ci_set_threads =
            (CI_BOOL(*)(void * p_codec, CI_UINT32 num_threads)) ci_jp2_set_threads;

        l_codec->m_codec = ci_jp2_create(CI_FALSE);
        if (! l_codec->m_codec) {
            ci_free(l_codec);
            return 00;
        }

        break;

    case CI_CODEC_UNKNOWN:
    case CI_CODEC_JPT:
    default:
        ci_free(l_codec);
        return 00;
    }

    ci_set_default_event_handler(&(l_codec->m_event_mgr));
    return (ci_codec_t*) l_codec;
}

void CI_CALLCONV ci_set_default_encoder_parameters(ci_cparameters_t
        *parameters)
{
    if (parameters) {
        memset(parameters, 0, sizeof(ci_cparameters_t));
        /* default coding parameters */
        parameters->cp_cinema = CI_OFF; /* DEPRECATED */
        parameters->rsiz = CI_PROFILE_NONE;
        parameters->max_comp_size = 0;
        parameters->numresolution = CI_COMP_PARAM_DEFAULT_NUMRESOLUTION;
        parameters->cp_rsiz = CI_STD_RSIZ; /* DEPRECATED */
        parameters->cblockw_init = CI_COMP_PARAM_DEFAULT_CBLOCKW;
        parameters->cblockh_init = CI_COMP_PARAM_DEFAULT_CBLOCKH;
        parameters->prog_order = CI_COMP_PARAM_DEFAULT_PROG_ORDER;
        parameters->roi_compno = -1;        /* no ROI */
        parameters->subsampling_dx = 1;
        parameters->subsampling_dy = 1;
        parameters->tp_on = 0;
        parameters->decod_format = -1;
        parameters->cod_format = -1;
        parameters->tcp_rates[0] = 0;
        parameters->tcp_numlayers = 0;
        parameters->cp_disto_alloc = 0;
        parameters->cp_fixed_alloc = 0;
        parameters->cp_fixed_quality = 0;
        parameters->jpip_on = CI_FALSE;
        /* UniPG>> */
#ifdef USE_JPWL
        parameters->jpwl_epc_on = CI_FALSE;
        parameters->jpwl_hprot_MH = -1; /* -1 means unassigned */
        {
            int i;
            for (i = 0; i < JPWL_MAX_NO_TILESPECS; i++) {
                parameters->jpwl_hprot_TPH_tileno[i] = -1; /* unassigned */
                parameters->jpwl_hprot_TPH[i] = 0; /* absent */
            }
        };
        {
            int i;
            for (i = 0; i < JPWL_MAX_NO_PACKSPECS; i++) {
                parameters->jpwl_pprot_tileno[i] = -1; /* unassigned */
                parameters->jpwl_pprot_packno[i] = -1; /* unassigned */
                parameters->jpwl_pprot[i] = 0; /* absent */
            }
        };
        parameters->jpwl_sens_size = 0; /* 0 means no ESD */
        parameters->jpwl_sens_addr = 0; /* 0 means auto */
        parameters->jpwl_sens_range = 0; /* 0 means packet */
        parameters->jpwl_sens_MH = -1; /* -1 means unassigned */
        {
            int i;
            for (i = 0; i < JPWL_MAX_NO_TILESPECS; i++) {
                parameters->jpwl_sens_TPH_tileno[i] = -1; /* unassigned */
                parameters->jpwl_sens_TPH[i] = -1; /* absent */
            }
        };
#endif /* USE_JPWL */
        /* <<UniPG */
    }
}

CI_BOOL CI_CALLCONV ci_setup_encoder(ci_codec_t *p_codec,
                                        ci_cparameters_t *parameters,
                                        ci_image_t *p_image)
{
    if (p_codec && parameters && p_image) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;

        if (! l_codec->is_decompressor) {
            return l_codec->m_codec_data.m_compression.ci_setup_encoder(l_codec->m_codec,
                    parameters,
                    p_image,
                    &(l_codec->m_event_mgr));
        }
    }

    return CI_FALSE;
}

/* ----------------------------------------------------------------------- */

CI_BOOL CI_CALLCONV ci_encoder_set_extra_options(ci_codec_t *p_codec,
        const char* const* options)
{
    if (p_codec) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;

        if (! l_codec->is_decompressor) {
            return l_codec->m_codec_data.m_compression.ci_encoder_set_extra_options(
                       l_codec->m_codec,
                       options,
                       &(l_codec->m_event_mgr));
        }
    }

    return CI_FALSE;
}

/* ----------------------------------------------------------------------- */

CI_BOOL CI_CALLCONV ci_start_compress(ci_codec_t *p_codec,
        ci_image_t * p_image,
        ci_stream_t *p_stream)
{
    if (p_codec && p_stream) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;
        ci_stream_private_t * l_stream = (ci_stream_private_t *) p_stream;

        if (! l_codec->is_decompressor) {
            return l_codec->m_codec_data.m_compression.ci_start_compress(l_codec->m_codec,
                    l_stream,
                    p_image,
                    &(l_codec->m_event_mgr));
        }
    }

    return CI_FALSE;
}

CI_BOOL CI_CALLCONV ci_encode(ci_codec_t *p_info, ci_stream_t *p_stream)
{
    if (p_info && p_stream) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_info;
        ci_stream_private_t * l_stream = (ci_stream_private_t *) p_stream;

        if (! l_codec->is_decompressor) {
            return l_codec->m_codec_data.m_compression.ci_encode(l_codec->m_codec,
                    l_stream,
                    &(l_codec->m_event_mgr));
        }
    }

    return CI_FALSE;

}

CI_BOOL CI_CALLCONV ci_end_compress(ci_codec_t *p_codec,
                                       ci_stream_t *p_stream)
{
    if (p_codec && p_stream) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;
        ci_stream_private_t * l_stream = (ci_stream_private_t *) p_stream;

        if (! l_codec->is_decompressor) {
            return l_codec->m_codec_data.m_compression.ci_end_compress(l_codec->m_codec,
                    l_stream,
                    &(l_codec->m_event_mgr));
        }
    }
    return CI_FALSE;

}

CI_BOOL CI_CALLCONV ci_end_decompress(ci_codec_t *p_codec,
        ci_stream_t *p_stream)
{
    if (p_codec && p_stream) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;
        ci_stream_private_t * l_stream = (ci_stream_private_t *) p_stream;

        if (! l_codec->is_decompressor) {
            return CI_FALSE;
        }

        return l_codec->m_codec_data.m_decompression.ci_end_decompress(
                   l_codec->m_codec,
                   l_stream,
                   &(l_codec->m_event_mgr));
    }

    return CI_FALSE;
}

CI_BOOL CI_CALLCONV ci_set_MCT(ci_cparameters_t *parameters,
                                  CI_FLOAT32 * pEncodingMatrix,
                                  CI_INT32 * p_dc_shift, CI_UINT32 pNbComp)
{
    CI_UINT32 l_matrix_size = pNbComp * pNbComp * (CI_UINT32)sizeof(CI_FLOAT32);
    CI_UINT32 l_dc_shift_size = pNbComp * (CI_UINT32)sizeof(CI_INT32);
    CI_UINT32 l_mct_total_size = l_matrix_size + l_dc_shift_size;

    /* add MCT capability */
    if (CI_IS_PART2(parameters->rsiz)) {
        parameters->rsiz |= CI_EXTENSION_MCT;
    } else {
        parameters->rsiz = ((CI_PROFILE_PART2) | (CI_EXTENSION_MCT));
    }
    parameters->irreversible = 1;

    /* use array based MCT */
    parameters->tcp_mct = 2;
    parameters->mct_data = ci_malloc(l_mct_total_size);
    if (! parameters->mct_data) {
        return CI_FALSE;
    }

    memcpy(parameters->mct_data, pEncodingMatrix, l_matrix_size);
    memcpy(((CI_BYTE *) parameters->mct_data) +  l_matrix_size, p_dc_shift,
           l_dc_shift_size);

    return CI_TRUE;
}

CI_BOOL CI_CALLCONV ci_write_tile(ci_codec_t *p_codec,
                                     CI_UINT32 p_tile_index,
                                     CI_BYTE * p_data,
                                     CI_UINT32 p_data_size,
                                     ci_stream_t *p_stream)
{
    if (p_codec && p_stream && p_data) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;
        ci_stream_private_t * l_stream = (ci_stream_private_t *) p_stream;

        if (l_codec->is_decompressor) {
            return CI_FALSE;
        }

        return l_codec->m_codec_data.m_compression.ci_write_tile(l_codec->m_codec,
                p_tile_index,
                p_data,
                p_data_size,
                l_stream,
                &(l_codec->m_event_mgr));
    }

    return CI_FALSE;
}

/* ---------------------------------------------------------------------- */

void CI_CALLCONV ci_destroy_codec(ci_codec_t *p_codec)
{
    if (p_codec) {
        ci_codec_private_t * l_codec = (ci_codec_private_t *) p_codec;

        if (l_codec->is_decompressor) {
            l_codec->m_codec_data.m_decompression.ci_destroy(l_codec->m_codec);
        } else {
            l_codec->m_codec_data.m_compression.ci_destroy(l_codec->m_codec);
        }

        l_codec->m_codec = 00;
        ci_free(l_codec);
    }
}

/* ---------------------------------------------------------------------- */

void CI_CALLCONV ci_dump_codec(ci_codec_t *p_codec,
                                 CI_INT32 info_flag,
                                 FILE* output_stream)
{
    if (p_codec) {
        ci_codec_private_t* l_codec = (ci_codec_private_t*) p_codec;

        l_codec->ci_dump_codec(l_codec->m_codec, info_flag, output_stream);
        return;
    }

    /* TODO return error */
    /* fprintf(stderr, "[ERROR] Input parameter of the dump_codec function are incorrect.\n"); */
    return;
}

ci_codestream_info_v2_t* CI_CALLCONV ci_get_cstr_info(ci_codec_t *p_codec)
{
    if (p_codec) {
        ci_codec_private_t* l_codec = (ci_codec_private_t*) p_codec;

        return l_codec->ci_get_codec_info(l_codec->m_codec);
    }

    return NULL;
}

void CI_CALLCONV ci_destroy_cstr_info(ci_codestream_info_v2_t **cstr_info)
{
    if (cstr_info) {

        if ((*cstr_info)->m_default_tile_info.tccp_info) {
            ci_free((*cstr_info)->m_default_tile_info.tccp_info);
        }

        if ((*cstr_info)->tile_info) {
            /* FIXME not used for the moment*/
        }

        ci_free((*cstr_info));
        (*cstr_info) = NULL;
    }
}

ci_codestream_index_t * CI_CALLCONV ci_get_cstr_index(ci_codec_t *p_codec)
{
    if (p_codec) {
        ci_codec_private_t* l_codec = (ci_codec_private_t*) p_codec;

        return l_codec->ci_get_codec_index(l_codec->m_codec);
    }

    return NULL;
}

void CI_CALLCONV ci_destroy_cstr_index(ci_codestream_index_t **p_cstr_index)
{
    if (*p_cstr_index) {
        j2k_destroy_cstr_index(*p_cstr_index);
        (*p_cstr_index) = NULL;
    }
}

ci_stream_t* CI_CALLCONV ci_stream_create_default_file_stream(
    const char *fname, CI_BOOL p_is_read_stream)
{
    return ci_stream_create_file_stream(fname, CI_J2K_STREAM_CHUNK_SIZE,
                                         p_is_read_stream);
}

ci_stream_t* CI_CALLCONV ci_stream_create_file_stream(
    const char *fname,
    CI_SIZE_T p_size,
    CI_BOOL p_is_read_stream)
{
    ci_stream_t* l_stream = 00;
    FILE *p_file;
    const char *mode;

    if (! fname) {
        return NULL;
    }

    if (p_is_read_stream) {
        mode = "rb";
    } else {
        mode = "wb";
    }

    p_file = fopen(fname, mode);

    if (! p_file) {
        return NULL;
    }

    l_stream = ci_stream_create(p_size, p_is_read_stream);
    if (! l_stream) {
        fclose(p_file);
        return NULL;
    }

    ci_stream_set_user_data(l_stream, p_file, ci_close_from_file);
    ci_stream_set_user_data_length(l_stream,
                                    ci_get_data_length_from_file(p_file));
    ci_stream_set_read_function(l_stream, ci_read_from_file);
    ci_stream_set_write_function(l_stream,
                                  (ci_stream_write_fn) ci_write_from_file);
    ci_stream_set_skip_function(l_stream, ci_skip_from_file);
    ci_stream_set_seek_function(l_stream, ci_seek_from_file);

    return l_stream;
}


void* CI_CALLCONV ci_image_data_alloc(CI_SIZE_T size)
{
    void* ret = ci_aligned_malloc(size);
    /* printf("ci_image_data_alloc %p\n", ret); */
    return ret;
}

void CI_CALLCONV ci_image_data_free(void* ptr)
{
    /* printf("ci_image_data_free %p\n", ptr); */
    ci_aligned_free(ptr);
}
