/*
 * The copyright in this software is being made available under the 2-clauses
 * BSD License, included below. This software may be subject to other third
 * party and contributor rights, including patent rights, and no such rights
 * are granted under this license.
 *
 * Copyright (c) 2002-2014, Universite catholique de Louvain (UCL), Belgium
 * Copyright (c) 2002-2014, Professor Benoit Macq
 * Copyright (c) 2002-2003, Yannick Verschueren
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
#ifndef CI_JP2_H
#define CI_JP2_H
/**
@file jp2.h
@brief The JPEG-2000 file format Reader/Writer (JP2)

*/

/** @defgroup JP2 JP2 - JPEG-2000 file format reader/writer */
/*@{*/

/*#define JPIP_JPIP 0x6a706970*/

#define     JP2_JP   0x6a502020    /**< JPEG 2000 signature box */
#define     JP2_FTYP 0x66747970    /**< File type box */
#define     JP2_JP2H 0x6a703268    /**< JP2 header box (super-box) */
#define     JP2_IHDR 0x69686472    /**< Image header box */
#define     JP2_COLR 0x636f6c72    /**< Colour specification box */
#define     JP2_JP2C 0x6a703263    /**< Contiguous codestream box */
#define     JP2_URL  0x75726c20    /**< Data entry URL box */
#define     JP2_PCLR 0x70636c72    /**< Palette box */
#define     JP2_CMAP 0x636d6170    /**< Component Mapping box */
#define     JP2_CDEF 0x63646566    /**< Channel Definition box */
#define     JP2_DTBL 0x6474626c    /**< Data Reference box */
#define     JP2_BPCC 0x62706363    /**< Bits per component box */
#define     JP2_JP2  0x6a703220    /**< File type fields */

/* For the future */
/* #define JP2_RES 0x72657320 */  /**< Resolution box (super-box) */
/* #define JP2_JP2I 0x6a703269 */  /**< Intellectual property box */
/* #define JP2_XML  0x786d6c20 */  /**< XML box */
/* #define JP2_UUID 0x75756994 */  /**< UUID box */
/* #define JP2_UINF 0x75696e66 */  /**< UUID info box (super-box) */
/* #define JP2_ULST 0x756c7374 */  /**< UUID list box */

/* ----------------------------------------------------------------------- */

typedef enum {
    JP2_STATE_NONE            = 0x0,
    JP2_STATE_SIGNATURE       = 0x1,
    JP2_STATE_FILE_TYPE       = 0x2,
    JP2_STATE_HEADER          = 0x4,
    JP2_STATE_CODESTREAM      = 0x8,
    JP2_STATE_END_CODESTREAM  = 0x10,
    JP2_STATE_UNKNOWN         = 0x7fffffff /* ISO C restricts enumerator values to range of 'int' */
}
JP2_STATE;

typedef enum {
    JP2_IMG_STATE_NONE        = 0x0,
    JP2_IMG_STATE_UNKNOWN     = 0x7fffffff
}
JP2_IMG_STATE;

/**
Channel description: channel index, type, association
*/
typedef struct ci_jp2_cdef_info {
    CI_UINT16 cn, typ, asoc;
} ci_jp2_cdef_info_t;

/**
Channel descriptions and number of descriptions
*/
typedef struct ci_jp2_cdef {
    ci_jp2_cdef_info_t *info;
    CI_UINT16 n;
} ci_jp2_cdef_t;

/**
Component mappings: channel index, mapping type, palette index
*/
typedef struct ci_jp2_cmap_comp {
    CI_UINT16 cmp;
    CI_BYTE mtyp, pcol;
} ci_jp2_cmap_comp_t;

/**
Palette data: table entries, palette columns
*/
typedef struct ci_jp2_pclr {
    CI_UINT32 *entries;
    CI_BYTE *channel_sign;
    CI_BYTE *channel_size;
    ci_jp2_cmap_comp_t *cmap;
    CI_UINT16 nr_entries;
    CI_BYTE nr_channels;
} ci_jp2_pclr_t;

/**
Collector for ICC profile, palette, component mapping, channel description
*/
typedef struct ci_jp2_color {
    CI_BYTE *icc_profile_buf;
    CI_UINT32 icc_profile_len;

    ci_jp2_cdef_t *jp2_cdef;
    ci_jp2_pclr_t *jp2_pclr;
    CI_BYTE jp2_has_colr;
} ci_jp2_color_t;

/**
JP2 component
*/
typedef struct ci_jp2_comps {
    CI_UINT32 depth;
    CI_UINT32 sgnd;
    CI_UINT32 bpcc;
} ci_jp2_comps_t;

/**
JPEG-2000 file format reader/writer
*/
typedef struct ci_jp2 {
    /** handle to the J2K codec  */
    ci_j2k_t *j2k;
    /** list of validation procedures */
    struct ci_procedure_list * m_validation_list;
    /** list of execution procedures */
    struct ci_procedure_list * m_procedure_list;

    /* width of image */
    CI_UINT32 w;
    /* height of image */
    CI_UINT32 h;
    /* number of components in the image */
    CI_UINT32 numcomps;
    CI_UINT32 bpc;
    CI_UINT32 C;
    CI_UINT32 UnkC;
    CI_UINT32 IPR;
    CI_UINT32 meth;
    CI_UINT32 approx;
    CI_UINT32 enumcs;
    CI_UINT32 precedence;
    CI_UINT32 brand;
    CI_UINT32 minversion;
    CI_UINT32 numcl;
    CI_UINT32 *cl;
    ci_jp2_comps_t *comps;
    /* FIXME: The following two variables are used to save offset
      as we write out a JP2 file to disk. This mechanism is not flexible
      as codec writers will need to extand those fields as new part
      of the standard are implemented.
    */
    CI_OFF_T j2k_codestream_offset;
    CI_OFF_T jpip_iptr_offset;
    CI_BOOL jpip_on;
    CI_UINT32 jp2_state;
    CI_UINT32 jp2_img_state;

    ci_jp2_color_t color;

    CI_BOOL ignore_pclr_cmap_cdef;
    CI_BYTE has_jp2h;
    CI_BYTE has_ihdr;
}
ci_jp2_t;

/**
JP2 Box
*/
typedef struct ci_jp2_box {
    CI_UINT32 length;
    CI_UINT32 type;
    CI_INT32 init_pos;
} ci_jp2_box_t;

typedef struct ci_jp2_header_handler {
    /* marker value */
    CI_UINT32 id;
    /* action linked to the marker */
    CI_BOOL(*handler)(ci_jp2_t *jp2,
                       CI_BYTE *p_header_data,
                       CI_UINT32 p_header_size,
                       ci_event_mgr_t * p_manager);
}
ci_jp2_header_handler_t;


typedef struct ci_jp2_img_header_writer_handler {
    /* action to perform */
    CI_BYTE*   (*handler)(ci_jp2_t *jp2, CI_UINT32 * p_data_size);
    /* result of the action : data */
    CI_BYTE*   m_data;
    /* size of data */
    CI_UINT32  m_size;
}
ci_jp2_img_header_writer_handler_t;

/** @name Exported functions */
/*@{*/
/* ----------------------------------------------------------------------- */

/**
Setup the decoder decoding parameters using user parameters.
Decoding parameters are returned in jp2->j2k->cp.
@param jp2 JP2 decompressor handle
@param parameters decompression parameters
*/
void ci_jp2_setup_decoder(ci_jp2_t *jp2, ci_dparameters_t *parameters);

/**
Set the strict mode parameter.  When strict mode is enabled, the entire
bitstream must be decoded or an error is returned.  When it is disabled,
the decoder will decode partial bitstreams.
@param jp2 JP2 decompressor handle
@param strict CI_TRUE for strict mode
*/
void ci_jp2_decoder_set_strict_mode(ci_jp2_t *jp2, CI_BOOL strict);

/** Allocates worker threads for the compressor/decompressor.
 *
 * @param jp2 JP2 decompressor handle
 * @param num_threads Number of threads.
 * @return CI_TRUE in case of success.
 */
CI_BOOL ci_jp2_set_threads(ci_jp2_t *jp2, CI_UINT32 num_threads);

/**
 * Decode an image from a JPEG-2000 file stream
 * @param jp2 JP2 decompressor handle
 * @param p_stream  FIXME DOC
 * @param p_image   FIXME DOC
 * @param p_manager FIXME DOC
 *
 * @return Returns a decoded image if successful, returns NULL otherwise
*/
CI_BOOL ci_jp2_decode(ci_jp2_t *jp2,
                        ci_stream_private_t *p_stream,
                        ci_image_t* p_image,
                        ci_event_mgr_t * p_manager);

/**
 * Setup the encoder parameters using the current image and using user parameters.
 * Coding parameters are returned in jp2->j2k->cp.
 *
 * @param jp2 JP2 compressor handle
 * @param parameters compression parameters
 * @param image input filled image
 * @param p_manager  FIXME DOC
 * @return CI_TRUE if successful, CI_FALSE otherwise
*/
CI_BOOL ci_jp2_setup_encoder(ci_jp2_t *jp2,
                               ci_cparameters_t *parameters,
                               ci_image_t *image,
                               ci_event_mgr_t * p_manager);

/**
Encode an image into a JPEG-2000 file stream
@param jp2      JP2 compressor handle
@param stream    Output buffer stream
@param p_manager  event manager
@return Returns true if successful, returns false otherwise
*/
CI_BOOL ci_jp2_encode(ci_jp2_t *jp2,
                        ci_stream_private_t *stream,
                        ci_event_mgr_t * p_manager);


/**
 * Starts a compression scheme, i.e. validates the codec parameters, writes the header.
 *
 * @param  jp2    the jpeg2000 file codec.
 * @param  stream    the stream object.
 * @param  p_image   FIXME DOC
 * @param p_manager FIXME DOC
 *
 * @return true if the codec is valid.
 */
CI_BOOL ci_jp2_start_compress(ci_jp2_t *jp2,
                                ci_stream_private_t *stream,
                                ci_image_t * p_image,
                                ci_event_mgr_t * p_manager);


/**
 * Ends the compression procedures and possibiliy add data to be read after the
 * codestream.
 */
CI_BOOL ci_jp2_end_compress(ci_jp2_t *jp2,
                              ci_stream_private_t *cio,
                              ci_event_mgr_t * p_manager);

/* ----------------------------------------------------------------------- */

/**
 * Ends the decompression procedures and possibiliy add data to be read after the
 * codestream.
 */
CI_BOOL ci_jp2_end_decompress(ci_jp2_t *jp2,
                                ci_stream_private_t *cio,
                                ci_event_mgr_t * p_manager);

/**
 * Reads a jpeg2000 file header structure.
 *
 * @param p_stream the stream to read data from.
 * @param jp2 the jpeg2000 file header structure.
 * @param p_image   FIXME DOC
 * @param p_manager the user event manager.
 *
 * @return true if the box is valid.
 */
CI_BOOL ci_jp2_read_header(ci_stream_private_t *p_stream,
                             ci_jp2_t *jp2,
                             ci_image_t ** p_image,
                             ci_event_mgr_t * p_manager);

/** Sets the indices of the components to decode.
 *
 * @param jp2 JP2 decompressor handle
 * @param numcomps Number of components to decode.
 * @param comps_indices Array of num_compts indices (numbering starting at 0)
 *                     corresponding to the components to decode.
 * @param p_manager Event manager;
 *
 * @return CI_TRUE in case of success.
 */
CI_BOOL ci_jp2_set_decoded_components(ci_jp2_t *jp2,
                                        CI_UINT32 numcomps,
                                        const CI_UINT32* comps_indices,
                                        ci_event_mgr_t * p_manager);

/**
 * Reads a tile header.
 * @param  p_jp2         the jpeg2000 codec.
 * @param  p_tile_index  FIXME DOC
 * @param  p_data_size   FIXME DOC
 * @param  p_tile_x0     FIXME DOC
 * @param  p_tile_y0     FIXME DOC
 * @param  p_tile_x1     FIXME DOC
 * @param  p_tile_y1     FIXME DOC
 * @param  p_nb_comps    FIXME DOC
 * @param  p_go_on       FIXME DOC
 * @param  p_stream      the stream to write data to.
 * @param  p_manager     the user event manager.
 */
CI_BOOL ci_jp2_read_tile_header(ci_jp2_t * p_jp2,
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

/**
 * Writes a tile.
 *
 * @param  p_jp2    the jpeg2000 codec.
 * @param p_tile_index  FIXME DOC
 * @param p_data        FIXME DOC
 * @param p_data_size   FIXME DOC
 * @param  p_stream      the stream to write data to.
 * @param  p_manager  the user event manager.
 */
CI_BOOL ci_jp2_write_tile(ci_jp2_t *p_jp2,
                            CI_UINT32 p_tile_index,
                            CI_BYTE * p_data,
                            CI_UINT32 p_data_size,
                            ci_stream_private_t *p_stream,
                            ci_event_mgr_t * p_manager);

/**
 * Decode tile data.
 * @param  p_jp2    the jpeg2000 codec.
 * @param  p_tile_index FIXME DOC
 * @param  p_data       FIXME DOC
 * @param  p_data_size  FIXME DOC
 * @param  p_stream      the stream to write data to.
 * @param  p_manager  the user event manager.
 *
 * @return FIXME DOC
 */
CI_BOOL ci_jp2_decode_tile(ci_jp2_t * p_jp2,
                             CI_UINT32 p_tile_index,
                             CI_BYTE * p_data,
                             CI_UINT32 p_data_size,
                             ci_stream_private_t *p_stream,
                             ci_event_mgr_t * p_manager);

/**
 * Creates a jpeg2000 file decompressor.
 *
 * @return  an empty jpeg2000 file codec.
 */
ci_jp2_t* ci_jp2_create(CI_BOOL p_is_decoder);

/**
Destroy a JP2 decompressor handle
@param jp2 JP2 decompressor handle to destroy
*/
void ci_jp2_destroy(ci_jp2_t *jp2);


/**
 * Sets the given area to be decoded. This function should be called right after ci_read_header and before any tile header reading.
 *
 * @param  p_jp2      the jpeg2000 codec.
 * @param  p_image     FIXME DOC
 * @param  p_start_x   the left position of the rectangle to decode (in image coordinates).
 * @param  p_start_y    the up position of the rectangle to decode (in image coordinates).
 * @param  p_end_x      the right position of the rectangle to decode (in image coordinates).
 * @param  p_end_y      the bottom position of the rectangle to decode (in image coordinates).
 * @param  p_manager    the user event manager
 *
 * @return  true      if the area could be set.
 */
CI_BOOL ci_jp2_set_decode_area(ci_jp2_t *p_jp2,
                                 ci_image_t* p_image,
                                 CI_INT32 p_start_x, CI_INT32 p_start_y,
                                 CI_INT32 p_end_x, CI_INT32 p_end_y,
                                 ci_event_mgr_t * p_manager);

/**
*
*/
CI_BOOL ci_jp2_get_tile(ci_jp2_t *p_jp2,
                          ci_stream_private_t *p_stream,
                          ci_image_t* p_image,
                          ci_event_mgr_t * p_manager,
                          CI_UINT32 tile_index);


/**
 *
 */
CI_BOOL ci_jp2_set_decoded_resolution_factor(ci_jp2_t *p_jp2,
        CI_UINT32 res_factor,
        ci_event_mgr_t * p_manager);

/**
 * Specify extra options for the encoder.
 *
 * @param  p_jp2        the jpeg2000 codec.
 * @param  p_options    options
 * @param  p_manager    the user event manager
 *
 * @see ci_encoder_set_extra_options() for more details.
 */
CI_BOOL ci_jp2_encoder_set_extra_options(
    ci_jp2_t *p_jp2,
    const char* const* p_options,
    ci_event_mgr_t * p_manager);


/* TODO MSD: clean these 3 functions */
/**
 * Dump some elements from the JP2 decompression structure .
 *
 *@param p_jp2        the jp2 codec.
 *@param flag        flag to describe what elements are dump.
 *@param out_stream      output stream where dump the elements.
 *
*/
void jp2_dump(ci_jp2_t* p_jp2, CI_INT32 flag, FILE* out_stream);

/**
 * Get the codestream info from a JPEG2000 codec.
 *
 *@param  p_jp2        jp2 codec.
 *
 *@return  the codestream information extract from the jpg2000 codec
 */
ci_codestream_info_v2_t* jp2_get_cstr_info(ci_jp2_t* p_jp2);

/**
 * Get the codestream index from a JPEG2000 codec.
 *
 *@param  p_jp2        jp2 codec.
 *
 *@return  the codestream index extract from the jpg2000 codec
 */
ci_codestream_index_t* jp2_get_cstr_index(ci_jp2_t* p_jp2);


/*@}*/

/*@}*/

#endif /* CI_JP2_H */

