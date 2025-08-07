/*
 * $Id: cidx_manager.c 897 2011-08-28 21:43:57Z Kaori.Hagihara@gmail.com $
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

#include "ci_includes.h"


/*
 * Write CPTR Codestream finder box
 *
 * @param[in] coff offset of j2k codestream
 * @param[in] clen length of j2k codestream
 * @param[in] cio  file output handle
 */

void ci_write_cptr(int coff, int clen, ci_stream_private_t *cio,
                    ci_event_mgr_t * p_manager);





int ci_write_cidx(int offset, ci_stream_private_t *cio,
                   ci_codestream_info_t cstr_info, int j2klen,
                   ci_event_mgr_t * p_manager)
{
    int i;
    CI_OFF_T lenp;
    CI_UINT32 len;
    ci_jp2_box_t *box;
    int num_box = 0;
    CI_BOOL  EPHused;
    CI_BYTE l_data_header [4];

    lenp = -1;
    box = (ci_jp2_box_t *)ci_calloc(32, sizeof(ci_jp2_box_t));
    if (box == NULL) {
        return 0;
    }
    for (i = 0; i < 2; i++) {

        if (i) {
            ci_stream_seek(cio, lenp, p_manager);
        }


        lenp = ci_stream_tell(cio);

        ci_stream_skip(cio, 4, p_manager); /* L [at the end] */

        ci_write_bytes(l_data_header, JPIP_CIDX, 4); /* CIDX */
        ci_stream_write_data(cio, l_data_header, 4, p_manager);

        ci_write_cptr(offset, cstr_info.codestream_size, cio, p_manager);

        ci_write_manf(i, num_box, box, cio, p_manager);

        num_box = 0;
        box[num_box].length = (CI_UINT32)ci_write_mainmhix(offset, cstr_info, cio,
                              p_manager);
        box[num_box].type = JPIP_MHIX;
        num_box++;

        box[num_box].length = (CI_UINT32)ci_write_tpix(offset, cstr_info, j2klen, cio,
                              p_manager);
        box[num_box].type = JPIP_TPIX;
        num_box++;

        box[num_box].length = (CI_UINT32)ci_write_thix(offset, cstr_info, cio,
                              p_manager);
        box[num_box].type = JPIP_THIX;
        num_box++;

        EPHused = ci_check_EPHuse(offset, cstr_info.marker, cstr_info.marknum, cio,
                                   p_manager);

        box[num_box].length = (CI_UINT32)ci_write_ppix(offset, cstr_info, EPHused,
                              j2klen, cio, p_manager);
        box[num_box].type = JPIP_PPIX;
        num_box++;

        box[num_box].length = (CI_UINT32)ci_write_phix(offset, cstr_info, EPHused,
                              j2klen, cio, p_manager);
        box[num_box].type = JPIP_PHIX;
        num_box++;

        len = (CI_UINT32)(ci_stream_tell(cio) - lenp);
        ci_stream_seek(cio, lenp, p_manager);
        ci_write_bytes(l_data_header, len, 4); /* L  */
        ci_stream_write_data(cio, l_data_header, 4, p_manager);
        ci_stream_seek(cio, lenp + len, p_manager);
    }

    ci_free(box);

    return (int)len;
}



void ci_write_cptr(int coff, int clen, ci_stream_private_t *cio,
                    ci_event_mgr_t * p_manager)
{
    CI_BYTE l_data_header [3 * 8];
    CI_UINT32 len;
    CI_OFF_T lenp;


    lenp = ci_stream_tell(cio);
    ci_stream_skip(cio, 4, p_manager);                /* L [at the end]     */
    ci_write_bytes(l_data_header, JPIP_CPTR, 4);    /* T                  */
    ci_write_bytes(l_data_header + 4, 0, 2);          /* DR  A PRECISER !!  */
    ci_write_bytes(l_data_header + 6, 0, 2);          /* CONT               */
    ci_write_bytes(l_data_header + 8, (CI_UINT32)coff,
                    8);   /* COFF A PRECISER !! */
    ci_write_bytes(l_data_header + 16, (CI_UINT32)clen,
                    8);   /* CLEN               */
    ci_stream_write_data(cio, l_data_header, 3 * 8, p_manager);

    len = (CI_UINT32)(ci_stream_tell(cio) - lenp);
    ci_stream_seek(cio, lenp, p_manager);
    ci_write_bytes(l_data_header, len, 4);         /* L                  */
    ci_stream_write_data(cio, l_data_header, 4, p_manager);
    ci_stream_seek(cio, lenp + len, p_manager);

}



void ci_write_manf(int second,
                    int v,
                    ci_jp2_box_t *box,
                    ci_stream_private_t *cio,
                    ci_event_mgr_t * p_manager)
{
    CI_BYTE l_data_header [4];
    int i;
    CI_UINT32 len;
    CI_OFF_T lenp;

    lenp = ci_stream_tell(cio);
    ci_stream_skip(cio, 4, p_manager);              /* L [at the end]     */
    ci_write_bytes(l_data_header, JPIP_MANF, 4);    /* T                  */
    ci_stream_write_data(cio, l_data_header, 4, p_manager);

    if (second) {                         /* Write only during the second pass */
        for (i = 0; i < v; i++) {
            ci_write_bytes(l_data_header, box[i].length,
                            4);  /* Box length                     */
            ci_stream_write_data(cio, l_data_header, 4, p_manager);
            ci_write_bytes(l_data_header, box[i].type,
                            4);  /* Box type                       */
            ci_stream_write_data(cio, l_data_header, 4, p_manager);
        }
    }

    len = (CI_UINT32)(ci_stream_tell(cio) - lenp);
    ci_stream_seek(cio, lenp, p_manager);
    ci_write_bytes(l_data_header, len, 4);/* L                                 */
    ci_stream_write_data(cio, l_data_header, 4, p_manager);
    ci_stream_seek(cio, lenp + len, p_manager);
}


int ci_write_mainmhix(int coff, ci_codestream_info_t cstr_info,
                       ci_stream_private_t *cio,
                       ci_event_mgr_t * p_manager)
{
    CI_BYTE l_data_header [8];
    CI_UINT32 i;
    CI_UINT32 len;
    CI_OFF_T lenp;

    lenp = ci_stream_tell(cio);
    ci_stream_skip(cio, 4,
                    p_manager);               /* L [at the end]                    */
    ci_write_bytes(l_data_header, JPIP_MHIX,
                    4);     /* MHIX                              */
    ci_stream_write_data(cio, l_data_header, 4, p_manager);

    ci_write_bytes(l_data_header,
                    (CI_UINT32)(cstr_info.main_head_end - cstr_info.main_head_start + 1),
                    8);        /* TLEN                              */
    ci_stream_write_data(cio, l_data_header, 8, p_manager);

    for (i = 1; i < (CI_UINT32)cstr_info.marknum;
            i++) {  /* Marker restricted to 1 apparition, skip SOC marker */
        ci_write_bytes(l_data_header, cstr_info.marker[i].type, 2);
        ci_write_bytes(l_data_header + 2, 0, 2);
        ci_stream_write_data(cio, l_data_header, 4, p_manager);
        ci_write_bytes(l_data_header, (CI_UINT32)(cstr_info.marker[i].pos - coff), 8);
        ci_stream_write_data(cio, l_data_header, 8, p_manager);
        ci_write_bytes(l_data_header, (CI_UINT32)cstr_info.marker[i].len, 2);
        ci_stream_write_data(cio, l_data_header, 2, p_manager);
    }

    len = (CI_UINT32)(ci_stream_tell(cio) - lenp);
    ci_stream_seek(cio, lenp, p_manager);
    ci_write_bytes(l_data_header, len, 4); /* L  */
    ci_stream_write_data(cio, l_data_header, 4, p_manager);
    ci_stream_seek(cio, lenp + len, p_manager);

    return (int)len;
}

CI_BOOL ci_check_EPHuse(int coff, ci_marker_info_t *markers, int marknum,
                          ci_stream_private_t *cio,
                          ci_event_mgr_t * p_manager)
{
    CI_BYTE l_data_header [4];
    CI_BOOL EPHused = CI_FALSE;
    int i = 0;
    CI_OFF_T org_pos;
    unsigned int Scod;

    for (i = 0; i < marknum; i++) {
        if (markers[i].type == J2K_MS_COD) {
            org_pos = ci_stream_tell(cio);
            ci_stream_seek(cio, coff + markers[i].pos + 2, p_manager);

            ci_stream_read_data(cio, l_data_header, 1, p_manager);
            ci_read_bytes(l_data_header, &Scod, 1);
            if (((Scod >> 2) & 1)) {
                EPHused = CI_TRUE;
            }
            ci_stream_seek(cio, org_pos, p_manager);

            break;
        }
    }
    return EPHused;
}
