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
 * Copyright (c) 2006-2007, Parvatha Elangovan
 * Copyright (c) 2008, Jerome Fimes, Communications & Systemes <jerome.fimes@c-s.fr>
 * Copyright (c) 2011-2012, Centre National d'Etudes Spatiales (CNES), France
 * Copyright (c) 2012, CS Systemes d'Information, France
 *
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
#ifndef CI_J2K_H
#define CI_J2K_H
/**
@file j2k.h
@brief The JPEG-2000 Codestream Reader/Writer (J2K)

The functions in J2K.C have for goal to read/write the several parts of the codestream: markers and data.
*/

/** @defgroup J2K J2K - JPEG-2000 codestream reader/writer */
/*@{*/

#define J2K_CP_CSTY_PRT 0x01
#define J2K_CP_CSTY_SOP 0x02
#define J2K_CP_CSTY_EPH 0x04
#define J2K_CCP_CSTY_PRT 0x01
#define J2K_CCP_CBLKSTY_LAZY 0x01     /**< Selective arithmetic coding bypass */
#define J2K_CCP_CBLKSTY_RESET 0x02    /**< Reset context probabilities on coding pass boundaries */
#define J2K_CCP_CBLKSTY_TERMALL 0x04  /**< Termination on each coding pass */
#define J2K_CCP_CBLKSTY_VSC 0x08      /**< Vertically stripe causal context */
#define J2K_CCP_CBLKSTY_PTERM 0x10    /**< Predictable termination */
#define J2K_CCP_CBLKSTY_SEGSYM 0x20   /**< Segmentation symbols are used */
#define J2K_CCP_CBLKSTY_HT 0x40       /**< (high throughput) HT codeblocks */
#define J2K_CCP_CBLKSTY_HTMIXED 0x80  /**< MIXED mode HT codeblocks */
#define J2K_CCP_QNTSTY_NOQNT 0
#define J2K_CCP_QNTSTY_SIQNT 1
#define J2K_CCP_QNTSTY_SEQNT 2

/* ----------------------------------------------------------------------- */

#define J2K_MS_SOC 0xff4f   /**< SOC marker value */
#define J2K_MS_SOT 0xff90   /**< SOT marker value */
#define J2K_MS_SOD 0xff93   /**< SOD marker value */
#define J2K_MS_EOC 0xffd9   /**< EOC marker value */
#define J2K_MS_CAP 0xff50   /**< CAP marker value */
#define J2K_MS_SIZ 0xff51   /**< SIZ marker value */
#define J2K_MS_COD 0xff52   /**< COD marker value */
#define J2K_MS_COC 0xff53   /**< COC marker value */
#define J2K_MS_CPF 0xff59   /**< CPF marker value */
#define J2K_MS_RGN 0xff5e   /**< RGN marker value */
#define J2K_MS_QCD 0xff5c   /**< QCD marker value */
#define J2K_MS_QCC 0xff5d   /**< QCC marker value */
#define J2K_MS_POC 0xff5f   /**< POC marker value */
#define J2K_MS_TLM 0xff55   /**< TLM marker value */
#define J2K_MS_PLM 0xff57   /**< PLM marker value */
#define J2K_MS_PLT 0xff58   /**< PLT marker value */
#define J2K_MS_PPM 0xff60   /**< PPM marker value */
#define J2K_MS_PPT 0xff61   /**< PPT marker value */
#define J2K_MS_SOP 0xff91   /**< SOP marker value */
#define J2K_MS_EPH 0xff92   /**< EPH marker value */
#define J2K_MS_CRG 0xff63   /**< CRG marker value */
#define J2K_MS_COM 0xff64   /**< COM marker value */
#define J2K_MS_CBD 0xff78   /**< CBD marker value */
#define J2K_MS_MCC 0xff75   /**< MCC marker value */
#define J2K_MS_MCT 0xff74   /**< MCT marker value */
#define J2K_MS_MCO 0xff77   /**< MCO marker value */

#define J2K_MS_UNK 0        /**< UNKNOWN marker value */

/* UniPG>> */
#ifdef USE_JPWL
#define J2K_MS_EPC 0xff68   /**< EPC marker value (Part 11: JPEG 2000 for Wireless) */
#define J2K_MS_EPB 0xff66   /**< EPB marker value (Part 11: JPEG 2000 for Wireless) */
#define J2K_MS_ESD 0xff67   /**< ESD marker value (Part 11: JPEG 2000 for Wireless) */
#define J2K_MS_RED 0xff69   /**< RED marker value (Part 11: JPEG 2000 for Wireless) */
#endif /* USE_JPWL */
#ifdef USE_JPSEC
#define J2K_MS_SEC 0xff65    /**< SEC marker value (Part 8: Secure JPEG 2000) */
#define J2K_MS_INSEC 0xff94  /**< INSEC marker value (Part 8: Secure JPEG 2000) */
#endif /* USE_JPSEC */
/* <<UniPG */

#define J2K_MAX_POCS    32      /**< Maximum number of POCs */

#define J2K_TCD_MATRIX_MAX_LAYER_COUNT 10
#define J2K_TCD_MATRIX_MAX_RESOLUTION_COUNT 10

/* ----------------------------------------------------------------------- */

/**
 * Values that specify the status of the decoding process when decoding the main header.
 * These values may be combined with a | operator.
 * */
typedef enum J2K_STATUS {
    J2K_STATE_NONE  =  0x0000, /**< a SOC marker is expected */
    J2K_STATE_MHSOC  = 0x0001, /**< a SOC marker is expected */
    J2K_STATE_MHSIZ  = 0x0002, /**< a SIZ marker is expected */
    J2K_STATE_MH     = 0x0004, /**< the decoding process is in the main header */
    J2K_STATE_TPHSOT = 0x0008, /**< the decoding process is in a tile part header and expects a SOT marker */
    J2K_STATE_TPH    = 0x0010, /**< the decoding process is in a tile part header */
    J2K_STATE_MT     = 0x0020, /**< the EOC marker has just been read */
    J2K_STATE_NEOC   = 0x0040, /**< the decoding process must not expect a EOC marker because the codestream is truncated */
    J2K_STATE_DATA   = 0x0080, /**< a tile header has been successfully read and codestream is expected */

    J2K_STATE_EOC    = 0x0100, /**< the decoding process has encountered the EOC marker */
    J2K_STATE_ERR    = 0x8000  /**< the decoding process has encountered an error (FIXME warning V1 = 0x0080)*/
} J2K_STATUS;

/**
 * Type of elements storing in the MCT data
 */
typedef enum MCT_ELEMENT_TYPE {
    MCT_TYPE_INT16 = 0,     /** MCT data is stored as signed shorts*/
    MCT_TYPE_INT32 = 1,     /** MCT data is stored as signed integers*/
    MCT_TYPE_FLOAT = 2,     /** MCT data is stored as floats*/
    MCT_TYPE_DOUBLE = 3     /** MCT data is stored as doubles*/
} J2K_MCT_ELEMENT_TYPE;

/**
 * Type of MCT array
 */
typedef enum MCT_ARRAY_TYPE {
    MCT_TYPE_DEPENDENCY = 0,
    MCT_TYPE_DECORRELATION = 1,
    MCT_TYPE_OFFSET = 2
} J2K_MCT_ARRAY_TYPE;

/* ----------------------------------------------------------------------- */

/**
T2 encoding mode
*/
typedef enum T2_MODE {
    THRESH_CALC = 0,    /** Function called in Rate allocation process*/
    FINAL_PASS = 1      /** Function called in Tier 2 process*/
} J2K_T2_MODE;

/**
 * Quantization stepsize
 */
typedef struct ci_stepsize {
    /** exponent */
    CI_INT32 expn;
    /** mantissa */
    CI_INT32 mant;
} ci_stepsize_t;

/**
Tile-component coding parameters
*/
typedef struct ci_tccp {
    /** coding style */
    CI_UINT32 csty;
    /** number of resolutions */
    CI_UINT32 numresolutions;
    /** code-blocks width */
    CI_UINT32 cblkw;
    /** code-blocks height */
    CI_UINT32 cblkh;
    /** code-block coding style */
    CI_UINT32 cblksty;
    /** discrete wavelet transform identifier */
    CI_UINT32 qmfbid;
    /** quantisation style */
    CI_UINT32 qntsty;
    /** stepsizes used for quantization */
    ci_stepsize_t stepsizes[CI_J2K_MAXBANDS];
    /** number of guard bits */
    CI_UINT32 numgbits;
    /** Region Of Interest shift */
    CI_INT32 roishift;
    /** precinct width */
    CI_UINT32 prcw[CI_J2K_MAXRLVLS];
    /** precinct height */
    CI_UINT32 prch[CI_J2K_MAXRLVLS];
    /** the dc_level_shift **/
    CI_INT32 m_dc_level_shift;
}
ci_tccp_t;



/**
 * FIXME DOC
 */
typedef struct ci_mct_data {
    J2K_MCT_ELEMENT_TYPE m_element_type;
    J2K_MCT_ARRAY_TYPE   m_array_type;
    CI_UINT32           m_index;
    CI_BYTE *           m_data;
    CI_UINT32           m_data_size;
}
ci_mct_data_t;

/**
 * FIXME DOC
 */
typedef struct ci_simple_mcc_decorrelation_data {
    CI_UINT32           m_index;
    CI_UINT32           m_nb_comps;
    ci_mct_data_t *     m_decorrelation_array;
    ci_mct_data_t *     m_offset_array;
    CI_BITFIELD         m_is_irreversible : 1;
}
ci_simple_mcc_decorrelation_data_t;

typedef struct ci_ppx_struct {
    CI_BYTE*   m_data; /* m_data == NULL => Zppx not read yet */
    CI_UINT32  m_data_size;
} ci_ppx;

/**
Tile coding parameters :
this structure is used to store coding/decoding parameters common to all
tiles (information like COD, COC in main header)
*/
typedef struct ci_tcp {
    /** coding style */
    CI_UINT32 csty;
    /** progression order */
    CI_PROG_ORDER prg;
    /** number of layers */
    CI_UINT32 numlayers;
    CI_UINT32 num_layers_to_decode;
    /** multi-component transform identifier */
    CI_UINT32 mct;
    /** rates of layers */
    CI_FLOAT32 rates[100];
    /** number of progression order changes */
    CI_UINT32 numpocs;
    /** progression order changes */
    ci_poc_t pocs[J2K_MAX_POCS];

    /** number of ppt markers (reserved size) */
    CI_UINT32 ppt_markers_count;
    /** ppt markers data (table indexed by Zppt) */
    ci_ppx* ppt_markers;

    /** packet header store there for future use in t2_decode_packet */
    CI_BYTE *ppt_data;
    /** used to keep a track of the allocated memory */
    CI_BYTE *ppt_buffer;
    /** Number of bytes stored inside ppt_data*/
    CI_UINT32 ppt_data_size;
    /** size of ppt_data*/
    CI_UINT32 ppt_len;
    /** PSNR values */
    CI_FLOAT32 distoratio[100];
    /** tile-component coding parameters */
    ci_tccp_t *tccps;
    /** current tile part number or -1 if first time into this tile */
    CI_INT32  m_current_tile_part_number;
    /** number of tile parts for the tile. */
    CI_UINT32 m_nb_tile_parts;
    /** data for the tile */
    CI_BYTE *      m_data;
    /** size of data */
    CI_UINT32      m_data_size;
    /** encoding norms */
    CI_FLOAT64 *   mct_norms;
    /** the mct decoding matrix */
    CI_FLOAT32 *   m_mct_decoding_matrix;
    /** the mct coding matrix */
    CI_FLOAT32 *   m_mct_coding_matrix;
    /** mct records */
    ci_mct_data_t * m_mct_records;
    /** the number of mct records. */
    CI_UINT32 m_nb_mct_records;
    /** the max number of mct records. */
    CI_UINT32 m_nb_max_mct_records;
    /** mcc records */
    ci_simple_mcc_decorrelation_data_t * m_mcc_records;
    /** the number of mct records. */
    CI_UINT32 m_nb_mcc_records;
    /** the max number of mct records. */
    CI_UINT32 m_nb_max_mcc_records;


    /***** FLAGS *******/
    /** If cod == 1 --> there was a COD marker for the present tile */
    CI_BITFIELD cod : 1;
    /** If ppt == 1 --> there was a PPT marker for the present tile */
    CI_BITFIELD ppt : 1;
    /** indicates if a POC marker has been used O:NO, 1:YES */
    CI_BITFIELD POC : 1;
} ci_tcp_t;


/**
Rate allocation strategy
*/
typedef enum {
    RATE_DISTORTION_RATIO = 0,    /** allocation by rate/distortion */
    FIXED_DISTORTION_RATIO = 1,   /** allocation by fixed distortion ratio (PSNR) (fixed quality) */
    FIXED_LAYER = 2,              /** allocation by fixed layer (number of passes per layer / resolution / subband) */
} J2K_QUALITY_LAYER_ALLOCATION_STRATEGY;


typedef struct ci_encoding_param {
    /** Maximum rate for each component. If == 0, component size limitation is not considered */
    CI_UINT32 m_max_comp_size;
    /** Position of tile part flag in progression order*/
    CI_INT32 m_tp_pos;
    /** fixed layer */
    CI_INT32 *m_matrice;
    /** Flag determining tile part generation*/
    CI_BYTE m_tp_flag;
    /** Quality layer allocation strategy */
    J2K_QUALITY_LAYER_ALLOCATION_STRATEGY m_quality_layer_alloc_strategy;
    /** Enabling Tile part generation*/
    CI_BITFIELD m_tp_on : 1;
}
ci_encoding_param_t;

typedef struct ci_decoding_param {
    /** if != 0, then original dimension divided by 2^(reduce); if == 0 or not used, image is decoded to the full resolution */
    CI_UINT32 m_reduce;
    /** if != 0, then only the first "layer" layers are decoded; if == 0 or not used, all the quality layers are decoded */
    CI_UINT32 m_layer;
}
ci_decoding_param_t;


/**
 * Coding parameters
 */
typedef struct ci_cp {
    /** Size of the image in bits*/
    /*int img_size;*/
    /** Rsiz*/
    CI_UINT16 rsiz;
    /** XTOsiz */
    CI_UINT32 tx0; /* MSD see norm */
    /** YTOsiz */
    CI_UINT32 ty0; /* MSD see norm */
    /** XTsiz */
    CI_UINT32 tdx;
    /** YTsiz */
    CI_UINT32 tdy;
    /** comment */
    CI_CHAR *comment;
    /** number of tiles in width */
    CI_UINT32 tw;
    /** number of tiles in height */
    CI_UINT32 th;

    /** number of ppm markers (reserved size) */
    CI_UINT32 ppm_markers_count;
    /** ppm markers data (table indexed by Zppm) */
    ci_ppx* ppm_markers;

    /** packet header store there for future use in t2_decode_packet */
    CI_BYTE *ppm_data;
    /** size of the ppm_data*/
    CI_UINT32 ppm_len;
    /** size of the ppm_data*/
    CI_UINT32 ppm_data_read;

    CI_BYTE *ppm_data_current;

    /** packet header storage original buffer */
    CI_BYTE *ppm_buffer;
    /** pointer remaining on the first byte of the first header if ppm is used */
    CI_BYTE *ppm_data_first;
    /** Number of bytes actually stored inside the ppm_data */
    CI_UINT32 ppm_data_size;
    /** use in case of multiple marker PPM (number of info already store) */
    CI_INT32 ppm_store;
    /** use in case of multiple marker PPM (case on non-finished previous info) */
    CI_INT32 ppm_previous;

    /** tile coding parameters */
    ci_tcp_t *tcps;

    union {
        ci_decoding_param_t m_dec;
        ci_encoding_param_t m_enc;
    }
    m_specific_param;

    /** CI_TRUE if entire bit stream must be decoded, CI_FALSE if partial bitstream decoding allowed */
    CI_BOOL strict;

    /* UniPG>> */
#ifdef USE_JPWL
    /** enables writing of EPC in MH, thus activating JPWL */
    CI_BOOL epc_on;
    /** enables writing of EPB, in case of activated JPWL */
    CI_BOOL epb_on;
    /** enables writing of ESD, in case of activated JPWL */
    CI_BOOL esd_on;
    /** enables writing of informative techniques of ESD, in case of activated JPWL */
    CI_BOOL info_on;
    /** enables writing of RED, in case of activated JPWL */
    CI_BOOL red_on;
    /** error protection method for MH (0,1,16,32,37-128) */
    int hprot_MH;
    /** tile number of header protection specification (>=0) */
    int hprot_TPH_tileno[JPWL_MAX_NO_TILESPECS];
    /** error protection methods for TPHs (0,1,16,32,37-128) */
    int hprot_TPH[JPWL_MAX_NO_TILESPECS];
    /** tile number of packet protection specification (>=0) */
    int pprot_tileno[JPWL_MAX_NO_PACKSPECS];
    /** packet number of packet protection specification (>=0) */
    int pprot_packno[JPWL_MAX_NO_PACKSPECS];
    /** error protection methods for packets (0,1,16,32,37-128) */
    int pprot[JPWL_MAX_NO_PACKSPECS];
    /** enables writing of ESD, (0/2/4 bytes) */
    int sens_size;
    /** sensitivity addressing size (0=auto/2/4 bytes) */
    int sens_addr;
    /** sensitivity range (0-3) */
    int sens_range;
    /** sensitivity method for MH (-1,0-7) */
    int sens_MH;
    /** tile number of sensitivity specification (>=0) */
    int sens_TPH_tileno[JPWL_MAX_NO_TILESPECS];
    /** sensitivity methods for TPHs (-1,0-7) */
    int sens_TPH[JPWL_MAX_NO_TILESPECS];
    /** enables JPWL correction at the decoder */
    CI_BOOL correct;
    /** expected number of components at the decoder */
    int exp_comps;
    /** maximum number of tiles at the decoder */
    CI_UINT32 max_tiles;
#endif /* USE_JPWL */

    /******** FLAGS *********/
    /** if ppm == 1 --> there was a PPM marker*/
    CI_BITFIELD ppm : 1;
    /** tells if the parameter is a coding or decoding one */
    CI_BITFIELD m_is_decoder : 1;
    /** whether different bit depth or sign per component is allowed. Decoder only for ow */
    CI_BITFIELD allow_different_bit_depth_sign : 1;
    /* <<UniPG */
} ci_cp_t;

/** Entry of a TLM marker segment */
typedef struct ci_j2k_tlm_tile_part_info {
    /** Tile index of the tile part. Ttlmi field */
    CI_UINT16 m_tile_index;
    /** Length in bytes, from the beginning of the SOT marker to the end of
     * the bit stream data for that tile-part. Ptlmi field */
    CI_UINT32 m_length;
} ci_j2k_tlm_tile_part_info_t;

/** Information got from the concatenation of TLM marker semgnets. */
typedef struct ci_j2k_tlm_info {
    /** Number of entries in m_tile_part_infos. */
    CI_UINT32 m_entries_count;
    /** Array of m_entries_count values. */
    ci_j2k_tlm_tile_part_info_t* m_tile_part_infos;

    CI_BOOL m_is_invalid;
} ci_j2k_tlm_info_t;

typedef struct ci_j2k_dec {
    /** locate in which part of the codestream the decoder is (main header, tile header, end) */
    CI_UINT32 m_state;
    /**
     * store decoding parameters common to all tiles (information like COD, COC in main header)
     */
    ci_tcp_t *m_default_tcp;
    CI_BYTE  *m_header_data;
    CI_UINT32 m_header_data_size;
    /** to tell the tile part length */
    CI_UINT32 m_sot_length;
    /** Only tiles index in the correct range will be decoded.*/
    CI_UINT32 m_start_tile_x;
    CI_UINT32 m_start_tile_y;
    CI_UINT32 m_end_tile_x;
    CI_UINT32 m_end_tile_y;

    /** Index of the tile to decode (used in get_tile) */
    CI_INT32 m_tile_ind_to_dec;
    /** Position of the last SOT marker read */
    CI_OFF_T m_last_sot_read_pos;

    /**
     * Indicate that the current tile-part is assume as the last tile part of the codestream.
     * It is useful in the case of PSot is equal to zero. The sot length will be compute in the
     * SOD reader function. FIXME NOT USED for the moment
     */
    CI_BOOL   m_last_tile_part;

    CI_UINT32   m_numcomps_to_decode;
    CI_UINT32  *m_comps_indices_to_decode;

    ci_j2k_tlm_info_t m_tlm;

    /** Below if used when there's TLM information available and we use
     * ci_set_decoded_area() to a subset of all tiles.
     */
    /* Current index in m_intersecting_tile_parts_offset[] to seek to */
    CI_UINT32  m_idx_intersecting_tile_parts;
    /* Number of elements of m_intersecting_tile_parts_offset[] */
    CI_UINT32  m_num_intersecting_tile_parts;
    /* Start offset of contributing tile parts */
    CI_OFF_T*  m_intersecting_tile_parts_offset;

    /** to tell that a tile can be decoded. */
    CI_BITFIELD m_can_decode : 1;
    CI_BITFIELD m_discard_tiles : 1;
    CI_BITFIELD m_skip_data : 1;
    /** TNsot correction : see issue 254 **/
    CI_BITFIELD m_nb_tile_parts_correction_checked : 1;
    CI_BITFIELD m_nb_tile_parts_correction : 1;

} ci_j2k_dec_t;

typedef struct ci_j2k_enc {
    /** Tile part number, regardless of poc, for each new poc, tp is reset to 1*/
    CI_UINT32 m_current_poc_tile_part_number; /* tp_num */

    /** Tile part number currently coding, taking into account POC. m_current_tile_part_number holds the total number of tile parts while encoding the last tile part.*/
    CI_UINT32 m_current_tile_part_number; /*cur_tp_num */

    /* whether to generate TLM markers */
    CI_BOOL   m_TLM;

    /* whether the Ttlmi field in a TLM marker is a byte (otherwise a uint16) */
    CI_BOOL   m_Ttlmi_is_byte;

    /**
    locate the start position of the TLM marker
    after encoding the tilepart, a jump (in j2k_write_sod) is done to the TLM marker to store the value of its length.
    */
    CI_OFF_T m_tlm_start;
    /**
     * Stores the sizes of the tlm.
     */
    CI_BYTE * m_tlm_sot_offsets_buffer;
    /**
     * The current offset of the tlm buffer.
     */
    CI_BYTE * m_tlm_sot_offsets_current;

    /** Total num of tile parts in whole image = num tiles* num tileparts in each tile*/
    /** used in TLMmarker*/
    CI_UINT32 m_total_tile_parts;   /* totnum_tp */

    /* encoded data for a tile */
    CI_BYTE * m_encoded_tile_data;

    /* size of the encoded_data */
    CI_UINT32 m_encoded_tile_size;

    /* encoded data for a tile */
    CI_BYTE * m_header_tile_data;

    /* size of the encoded_data */

    CI_UINT32 m_header_tile_data_size;

    /* whether to generate PLT markers */
    CI_BOOL   m_PLT;

    /* reserved bytes in m_encoded_tile_size for PLT markers */
    CI_UINT32 m_reserved_bytes_for_PLT;

    /** Number of components */
    CI_UINT32 m_nb_comps;

} ci_j2k_enc_t;



struct ci_tcd;
/**
JPEG-2000 codestream reader/writer
*/
typedef struct ci_j2k {
    /* J2K codestream is decoded*/
    CI_BOOL m_is_decoder;

    /* FIXME DOC*/
    union {
        ci_j2k_dec_t m_decoder;
        ci_j2k_enc_t m_encoder;
    }
    m_specific_param;

    /** pointer to the internal/private encoded / decoded image */
    ci_image_t* m_private_image;

    /* pointer to the output image (decoded)*/
    ci_image_t* m_output_image;

    /** Coding parameters */
    ci_cp_t m_cp;

    /** the list of procedures to exec **/
    ci_procedure_list_t *  m_procedure_list;

    /** the list of validation procedures to follow to make sure the code is valid **/
    ci_procedure_list_t *  m_validation_list;

    /** helper used to write the index file */
    ci_codestream_index_t *cstr_index;

    /** number of the tile currently concern by coding/decoding */
    CI_UINT32 m_current_tile_number;

    /** the current tile coder/decoder **/
    struct ci_tcd *    m_tcd;

    /** Thread pool */
    ci_thread_pool_t* m_tp;

    /** Image width coming from JP2 IHDR box. 0 from a pure codestream */
    CI_UINT32 ihdr_w;

    /** Image height coming from JP2 IHDR box. 0 from a pure codestream */
    CI_UINT32 ihdr_h;

    /** Set to 1 by the decoder initialization if CI_DPARAMETERS_DUMP_FLAG is set */
    unsigned int dump_state;
}
ci_j2k_t;




/** @name Exported functions */
/*@{*/
/* ----------------------------------------------------------------------- */

/**
Setup the decoder decoding parameters using user parameters.
Decoding parameters are returned in j2k->cp.
@param j2k J2K decompressor handle
@param parameters decompression parameters
*/
void ci_j2k_setup_decoder(ci_j2k_t *j2k, ci_dparameters_t *parameters);

void ci_j2k_decoder_set_strict_mode(ci_j2k_t *j2k, CI_BOOL strict);

CI_BOOL ci_j2k_set_threads(ci_j2k_t *j2k, CI_UINT32 num_threads);

/**
 * Creates a J2K compression structure
 *
 * @return Returns a handle to a J2K compressor if successful, returns NULL otherwise
*/
ci_j2k_t* ci_j2k_create_compress(void);


CI_BOOL ci_j2k_setup_encoder(ci_j2k_t *p_j2k,
                               ci_cparameters_t *parameters,
                               ci_image_t *image,
                               ci_event_mgr_t * p_manager);

/**
Converts an enum type progression order to string type
*/
const char *ci_j2k_convert_progression_order(CI_PROG_ORDER prg_order);

/* ----------------------------------------------------------------------- */
/*@}*/

/*@}*/

/**
 * Ends the decompression procedures and possibiliy add data to be read after the
 * codestream.
 */
CI_BOOL ci_j2k_end_decompress(ci_j2k_t *j2k,
                                ci_stream_private_t *p_stream,
                                ci_event_mgr_t * p_manager);

/**
 * Reads a jpeg2000 codestream header structure.
 *
 * @param p_stream the stream to read data from.
 * @param p_j2k the jpeg2000 codec.
 * @param p_image FIXME DOC
 * @param p_manager the user event manager.
 *
 * @return true if the box is valid.
 */
CI_BOOL ci_j2k_read_header(ci_stream_private_t *p_stream,
                             ci_j2k_t* p_j2k,
                             ci_image_t** p_image,
                             ci_event_mgr_t* p_manager);


/**
 * Destroys a jpeg2000 codec.
 *
 * @param   p_j2k   the jpeg20000 structure to destroy.
 */
void ci_j2k_destroy(ci_j2k_t *p_j2k);

/**
 * Destroys a codestream index structure.
 *
 * @param   p_cstr_ind  the codestream index parameter to destroy.
 */
void j2k_destroy_cstr_index(ci_codestream_index_t *p_cstr_ind);

/**
 * Decode tile data.
 * @param   p_j2k       the jpeg2000 codec.
 * @param   p_tile_index
 * @param p_data       FIXME DOC
 * @param p_data_size  FIXME DOC
 * @param   p_stream            the stream to write data to.
 * @param   p_manager   the user event manager.
 */
CI_BOOL ci_j2k_decode_tile(ci_j2k_t * p_j2k,
                             CI_UINT32 p_tile_index,
                             CI_BYTE * p_data,
                             CI_UINT32 p_data_size,
                             ci_stream_private_t *p_stream,
                             ci_event_mgr_t * p_manager);

/**
 * Reads a tile header.
 * @param   p_j2k       the jpeg2000 codec.
 * @param   p_tile_index FIXME DOC
 * @param   p_data_size FIXME DOC
 * @param   p_tile_x0 FIXME DOC
 * @param   p_tile_y0 FIXME DOC
 * @param   p_tile_x1 FIXME DOC
 * @param   p_tile_y1 FIXME DOC
 * @param   p_nb_comps FIXME DOC
 * @param   p_go_on FIXME DOC
 * @param   p_stream            the stream to write data to.
 * @param   p_manager   the user event manager.
 */
CI_BOOL ci_j2k_read_tile_header(ci_j2k_t * p_j2k,
                                  CI_UINT32 * p_tile_index,
                                  CI_UINT32 * p_data_size,
                                  CI_INT32 * p_tile_x0,
                                  CI_INT32 * p_tile_y0,
                                  CI_INT32 * p_tile_x1,
                                  CI_INT32 * p_tile_y1,
                                  CI_UINT32 * p_nb_comps,
                                  CI_BOOL * p_go_on,
                                  ci_stream_private_t *p_stream,
                                  ci_event_mgr_t * p_manager);


/** Sets the indices of the components to decode.
 *
 * @param p_j2k         the jpeg2000 codec.
 * @param numcomps      Number of components to decode.
 * @param comps_indices Array of num_compts indices (numbering starting at 0)
 *                      corresponding to the components to decode.
 * @param p_manager     Event manager
 *
 * @return CI_TRUE in case of success.
 */
CI_BOOL ci_j2k_set_decoded_components(ci_j2k_t *p_j2k,
                                        CI_UINT32 numcomps,
                                        const CI_UINT32* comps_indices,
                                        ci_event_mgr_t * p_manager);

/**
 * Sets the given area to be decoded. This function should be called right after ci_read_header and before any tile header reading.
 *
 * @param   p_j2k           the jpeg2000 codec.
 * @param   p_image     FIXME DOC
 * @param   p_start_x       the left position of the rectangle to decode (in image coordinates).
 * @param   p_start_y       the up position of the rectangle to decode (in image coordinates).
 * @param   p_end_x         the right position of the rectangle to decode (in image coordinates).
 * @param   p_end_y         the bottom position of the rectangle to decode (in image coordinates).
 * @param   p_manager       the user event manager
 *
 * @return  true            if the area could be set.
 */
CI_BOOL ci_j2k_set_decode_area(ci_j2k_t *p_j2k,
                                 ci_image_t* p_image,
                                 CI_INT32 p_start_x, CI_INT32 p_start_y,
                                 CI_INT32 p_end_x, CI_INT32 p_end_y,
                                 ci_event_mgr_t * p_manager);

/**
 * Creates a J2K decompression structure.
 *
 * @return a handle to a J2K decompressor if successful, NULL otherwise.
 */
ci_j2k_t* ci_j2k_create_decompress(void);


/**
 * Dump some elements from the J2K decompression structure .
 *
 *@param p_j2k              the jpeg2000 codec.
 *@param flag               flag to describe what elements are dump.
 *@param out_stream         output stream where dump the elements.
 *
*/
void j2k_dump(ci_j2k_t* p_j2k, CI_INT32 flag, FILE* out_stream);



/**
 * Dump an image header structure.
 *
 *@param image          the image header to dump.
 *@param dev_dump_flag      flag to describe if we are in the case of this function is use outside j2k_dump function
 *@param out_stream         output stream where dump the elements.
 */
void j2k_dump_image_header(ci_image_t* image, CI_BOOL dev_dump_flag,
                           FILE* out_stream);

/**
 * Dump a component image header structure.
 *
 *@param comp       the component image header to dump.
 *@param dev_dump_flag      flag to describe if we are in the case of this function is use outside j2k_dump function
 *@param out_stream         output stream where dump the elements.
 */
void j2k_dump_image_comp_header(ci_image_comp_t* comp, CI_BOOL dev_dump_flag,
                                FILE* out_stream);

/**
 * Get the codestream info from a JPEG2000 codec.
 *
 *@param    p_j2k               the component image header to dump.
 *
 *@return   the codestream information extract from the jpg2000 codec
 */
ci_codestream_info_v2_t* j2k_get_cstr_info(ci_j2k_t* p_j2k);

/**
 * Get the codestream index from a JPEG2000 codec.
 *
 *@param    p_j2k               the component image header to dump.
 *
 *@return   the codestream index extract from the jpg2000 codec
 */
ci_codestream_index_t* j2k_get_cstr_index(ci_j2k_t* p_j2k);

/**
 * Decode an image from a JPEG-2000 codestream
 * @param j2k J2K decompressor handle
 * @param p_stream  FIXME DOC
 * @param p_image   FIXME DOC
 * @param p_manager FIXME DOC
 * @return FIXME DOC
*/
CI_BOOL ci_j2k_decode(ci_j2k_t *j2k,
                        ci_stream_private_t *p_stream,
                        ci_image_t *p_image,
                        ci_event_mgr_t *p_manager);


CI_BOOL ci_j2k_get_tile(ci_j2k_t *p_j2k,
                          ci_stream_private_t *p_stream,
                          ci_image_t* p_image,
                          ci_event_mgr_t * p_manager,
                          CI_UINT32 tile_index);

CI_BOOL ci_j2k_set_decoded_resolution_factor(ci_j2k_t *p_j2k,
        CI_UINT32 res_factor,
        ci_event_mgr_t * p_manager);

/**
 * Specify extra options for the encoder.
 *
 * @param  p_j2k        the jpeg2000 codec.
 * @param  p_options    options
 * @param  p_manager    the user event manager
 *
 * @see ci_encoder_set_extra_options() for more details.
 */
CI_BOOL ci_j2k_encoder_set_extra_options(
    ci_j2k_t *p_j2k,
    const char* const* p_options,
    ci_event_mgr_t * p_manager);

/**
 * Writes a tile.
 * @param   p_j2k       the jpeg2000 codec.
 * @param p_tile_index FIXME DOC
 * @param p_data FIXME DOC
 * @param p_data_size FIXME DOC
 * @param   p_stream            the stream to write data to.
 * @param   p_manager   the user event manager.
 */
CI_BOOL ci_j2k_write_tile(ci_j2k_t * p_j2k,
                            CI_UINT32 p_tile_index,
                            CI_BYTE * p_data,
                            CI_UINT32 p_data_size,
                            ci_stream_private_t *p_stream,
                            ci_event_mgr_t * p_manager);

/**
 * Encodes an image into a JPEG-2000 codestream
 */
CI_BOOL ci_j2k_encode(ci_j2k_t * p_j2k,
                        ci_stream_private_t *cio,
                        ci_event_mgr_t * p_manager);

/**
 * Starts a compression scheme, i.e. validates the codec parameters, writes the header.
 *
 * @param   p_j2k       the jpeg2000 codec.
 * @param   p_stream            the stream object.
 * @param   p_image FIXME DOC
 * @param   p_manager   the user event manager.
 *
 * @return true if the codec is valid.
 */
CI_BOOL ci_j2k_start_compress(ci_j2k_t *p_j2k,
                                ci_stream_private_t *p_stream,
                                ci_image_t * p_image,
                                ci_event_mgr_t * p_manager);

/**
 * Ends the compression procedures and possibiliy add data to be read after the
 * codestream.
 */
CI_BOOL ci_j2k_end_compress(ci_j2k_t *p_j2k,
                              ci_stream_private_t *cio,
                              ci_event_mgr_t * p_manager);

CI_BOOL ci_j2k_setup_mct_encoding(ci_tcp_t * p_tcp, ci_image_t * p_image);


#endif /* CI_J2K_H */
