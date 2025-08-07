/*
 * $Id: thix_manager.c 897 2011-08-28 21:43:57Z Kaori.Hagihara@gmail.com $
 *
 * Copyright (c) 2002-2014, Universite catholique de Louvain (UCL), Belgium
 * Copyright (c) 2002-2014, Professor Benoit Macq
 * Copyright (c) 2003-2004, Yannick Verschueren
 * Copyright (c) 2010-2011, Kaori Hagihara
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

/*! \file
 *  \brief Modification of jpip.c from 2KAN indexer
 */

#include "ci_includes.h"



int ci_write_thix(int coff, ci_codestream_info_t cstr_info,
                   ci_stream_private_t *cio,
                   ci_event_mgr_t * p_manager)
{
    CI_BYTE l_data_header [4];
    int i;
    int tileno;
    ci_jp2_box_t *box;
    CI_UINT32 len;
    CI_OFF_T lenp;

    lenp = 0;
    box = (ci_jp2_box_t *)ci_calloc((size_t)(cstr_info.tw * cstr_info.th),
                                      sizeof(ci_jp2_box_t));
    if (box == NULL) {
        return 0;
    }
    for (i = 0; i < 2 ; i++) {
        if (i) {
            ci_stream_seek(cio, lenp, p_manager);
        }

        lenp = ci_stream_tell(cio);
        ci_stream_skip(cio, 4, p_manager);             /* L [at the end] */
        ci_write_bytes(l_data_header, JPIP_THIX, 4); /* THIX */
        ci_stream_write_data(cio, l_data_header, 4, p_manager);

        ci_write_manf(i, cstr_info.tw * cstr_info.th, box, cio, p_manager);

        for (tileno = 0; tileno < cstr_info.tw * cstr_info.th; tileno++) {
            box[tileno].length = (CI_UINT32)ci_write_tilemhix(coff, cstr_info, tileno,
                                 cio, p_manager);
            box[tileno].type = JPIP_MHIX;
        }

        len = (CI_UINT32)(ci_stream_tell(cio) - lenp);
        ci_stream_seek(cio, lenp, p_manager);
        ci_write_bytes(l_data_header, len, 4); /* L              */
        ci_stream_write_data(cio, l_data_header, 4, p_manager);
        ci_stream_seek(cio, lenp + len, p_manager);

    }

    ci_free(box);

    return (int)len;
}

/*
 * Write tile-part headers mhix box
 *
 * @param[in] coff      offset of j2k codestream
 * @param[in] cstr_info codestream information
 * @param[in] tileno    tile number
 * @param[in] cio       file output handle
 * @return              length of mhix box
 */
int ci_write_tilemhix(int coff, ci_codestream_info_t cstr_info, int tileno,
                       ci_stream_private_t *cio,
                       ci_event_mgr_t * p_manager)
{
    CI_BYTE l_data_header [8];
    int i;
    ci_tile_info_t tile;
    ci_tp_info_t tp;
    ci_marker_info_t *marker;
    CI_UINT32 len;
    CI_OFF_T lenp;

    lenp = ci_stream_tell(cio);
    ci_stream_skip(cio, 4,
                    p_manager);               /* L [at the end]                    */
    ci_write_bytes(l_data_header, JPIP_MHIX,
                    4);     /* MHIX                              */
    ci_stream_write_data(cio, l_data_header, 4, p_manager);

    tile = cstr_info.tile[tileno];
    tp = tile.tp[0];

    ci_write_bytes(l_data_header,
                    (CI_UINT32)(tp.tp_end_header - tp.tp_start_pos + 1),
                    8);        /* TLEN                              */
    ci_stream_write_data(cio, l_data_header, 8, p_manager);

    marker = cstr_info.tile[tileno].marker;

    for (i = 0; i < cstr_info.tile[tileno].marknum;
            i++) {        /* Marker restricted to 1 apparition */
        ci_write_bytes(l_data_header, marker[i].type, 2);
        ci_write_bytes(l_data_header + 2, 0, 2);
        ci_stream_write_data(cio, l_data_header, 4, p_manager);
        ci_write_bytes(l_data_header, (CI_UINT32)(marker[i].pos - coff), 8);
        ci_stream_write_data(cio, l_data_header, 8, p_manager);
        ci_write_bytes(l_data_header, (CI_UINT32)marker[i].len, 2);
        ci_stream_write_data(cio, l_data_header, 2, p_manager);
    }

    /*  free( marker);*/

    len = (CI_UINT32)(ci_stream_tell(cio) - lenp);
    ci_stream_seek(cio, lenp, p_manager);
    ci_write_bytes(l_data_header, len, 4); /* L  */
    ci_stream_write_data(cio, l_data_header, 4, p_manager);
    ci_stream_seek(cio, lenp + len, p_manager);

    return (int)len;
}
