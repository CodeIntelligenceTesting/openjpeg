/*
 * $Id: ppix_manager.c 897 2011-08-28 21:43:57Z Kaori.Hagihara@gmail.com $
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

/*
 * Write faix box of ppix
 *
 * @param[in] coff offset of j2k codestream
 * @param[in] compno    component number
 * @param[in] cstr_info codestream information
 * @param[in] EPHused   true if if EPH option used
 * @param[in] j2klen    length of j2k codestream
 * @param[in] cio       file output handle
 * @return              length of faix box
 */


int ci_write_ppix(int coff, ci_codestream_info_t cstr_info, CI_BOOL EPHused,
                   int j2klen, ci_stream_private_t *cio,
                   ci_event_mgr_t * p_manager)
{
    CI_BYTE l_data_header [4];
    int compno, i;
    ci_jp2_box_t *box;
    CI_OFF_T lenp;
    CI_UINT32 len;

    /*  printf("cstr_info.packno %d\n", cstr_info.packno); //NMAX? */

    lenp = -1;
    box = (ci_jp2_box_t *)ci_calloc((size_t)cstr_info.numcomps,
                                      sizeof(ci_jp2_box_t));
    if (box == NULL) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (i)

        {
            ci_stream_seek(cio, lenp, p_manager);
        }

        lenp = (CI_UINT32)(ci_stream_tell(cio));
        ci_stream_skip(cio, 4, p_manager);        /* L [at the end] */
        ci_write_bytes(l_data_header, JPIP_PPIX, 4); /* PPIX           */
        ci_stream_write_data(cio, l_data_header, 4, p_manager);

        ci_write_manf(i, cstr_info.numcomps, box, cio, p_manager);

        for (compno = 0; compno < cstr_info.numcomps; compno++) {
            box[compno].length = (CI_UINT32)ci_write_ppixfaix(coff, compno, cstr_info,
                                 EPHused, j2klen, cio, p_manager);
            box[compno].type = JPIP_FAIX;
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



int ci_write_ppixfaix(int coff, int compno, ci_codestream_info_t cstr_info,
                       CI_BOOL EPHused, int j2klen, ci_stream_private_t *cio,
                       ci_event_mgr_t * p_manager)
{
    CI_BYTE l_data_header [8];
    CI_UINT32 tileno, version, i, nmax, size_of_coding; /* 4 or 8*/
    CI_UINT32 len;
    CI_OFF_T lenp;
    ci_tile_info_t *tile_Idx;
    ci_packet_info_t packet;
    int resno, precno, layno;
    CI_UINT32 num_packet;
    int numOfres, numOfprec, numOflayers;
    packet.end_pos = packet.end_ph_pos = packet.start_pos = -1;
    (void)EPHused; /* unused ? */

    if (j2klen > pow(2, 32)) {
        size_of_coding =  8;
        version = 1;
    } else {
        size_of_coding = 4;
        version = 0;
    }

    lenp = ci_stream_tell(cio);
    ci_stream_skip(cio, 4, p_manager);         /* L [at the end]      */
    ci_write_bytes(l_data_header, JPIP_FAIX, 4); /* FAIX */
    ci_write_bytes(l_data_header, version, 1);
    ci_stream_write_data(cio, l_data_header, 1,
                          p_manager); /* Version 0 = 4 bytes */

    nmax = 0;
    for (i = 0; i <= (CI_UINT32)cstr_info.numdecompos[compno]; i++) {
        nmax += (CI_UINT32)(cstr_info.tile[0].ph[i] * cstr_info.tile[0].pw[i] *
                             cstr_info.numlayers);
    }

    ci_write_bytes(l_data_header, nmax, size_of_coding);       /* NMAX           */
    ci_stream_write_data(cio, l_data_header, size_of_coding, p_manager);
    ci_write_bytes(l_data_header, (CI_UINT32)(cstr_info.tw * cstr_info.th),
                    size_of_coding);  /* M              */
    ci_stream_write_data(cio, l_data_header, size_of_coding, p_manager);

    for (tileno = 0; tileno < (CI_UINT32)(cstr_info.tw * cstr_info.th); tileno++) {
        tile_Idx = &cstr_info.tile[ tileno];

        num_packet = 0;
        numOfres = cstr_info.numdecompos[compno] + 1;

        for (resno = 0; resno < numOfres ; resno++) {
            numOfprec = tile_Idx->pw[resno] * tile_Idx->ph[resno];
            for (precno = 0; precno < numOfprec; precno++) {
                numOflayers = cstr_info.numlayers;
                for (layno = 0; layno < numOflayers; layno++) {

                    switch (cstr_info.prog) {
                    case CI_LRCP:
                        packet = tile_Idx->packet[((layno * numOfres + resno) * cstr_info.numcomps +
                                                                               compno) * numOfprec + precno];
                        break;
                    case CI_RLCP:
                        packet = tile_Idx->packet[((resno * numOflayers + layno) * cstr_info.numcomps +
                                                                                  compno) * numOfprec + precno];
                        break;
                    case CI_RPCL:
                        packet = tile_Idx->packet[((resno * numOfprec + precno) * cstr_info.numcomps +
                                                                                 compno) * numOflayers + layno];
                        break;
                    case CI_PCRL:
                        packet = tile_Idx->packet[((precno * cstr_info.numcomps + compno) * numOfres +
                                                                                           resno) * numOflayers + layno];
                        break;
                    case CI_CPRL:
                        packet = tile_Idx->packet[((compno * numOfprec + precno) * numOfres + resno) *
                                                                                 numOflayers + layno];
                        break;
                    default:
                        fprintf(stderr, "failed to ppix indexing\n");
                    }

                    ci_write_bytes(l_data_header, (CI_UINT32)(packet.start_pos - coff),
                                    size_of_coding);            /* start position */
                    ci_stream_write_data(cio, l_data_header, size_of_coding, p_manager);
                    ci_write_bytes(l_data_header,
                                    (CI_UINT32)(packet.end_pos - packet.start_pos + 1),
                                    size_of_coding); /* length         */
                    ci_stream_write_data(cio, l_data_header, size_of_coding, p_manager);

                    num_packet++;
                }
            }
        }

        while (num_packet < nmax) {    /* PADDING */
            ci_write_bytes(l_data_header, 0,
                            size_of_coding); /* start position            */
            ci_stream_write_data(cio, l_data_header, size_of_coding, p_manager);
            ci_write_bytes(l_data_header, 0,
                            size_of_coding); /* length                    */
            ci_stream_write_data(cio, l_data_header, size_of_coding, p_manager);
            num_packet++;
        }
    }

    len = (CI_UINT32)(ci_stream_tell(cio) - lenp);
    ci_stream_seek(cio, lenp, p_manager);
    ci_write_bytes(l_data_header, len, 4); /* L  */
    ci_stream_write_data(cio, l_data_header, 4, p_manager);
    ci_stream_seek(cio, lenp + len, p_manager);

    return (int)len;
}
