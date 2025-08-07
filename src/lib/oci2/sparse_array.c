/*
 * The copyright in this software is being made available under the 2-clauses
 * BSD License, included below. This software may be subject to other third
 * party and contributor rights, including patent rights, and no such rights
 * are granted under this license.
 *
 * Copyright (c) 2017, IntoPix SA <contact@intopix.com>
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


struct ci_sparse_array_int32 {
    CI_UINT32 width;
    CI_UINT32 height;
    CI_UINT32 block_width;
    CI_UINT32 block_height;
    CI_UINT32 block_count_hor;
    CI_UINT32 block_count_ver;
    CI_INT32** data_blocks;
};

ci_sparse_array_int32_t* ci_sparse_array_int32_create(CI_UINT32 width,
        CI_UINT32 height,
        CI_UINT32 block_width,
        CI_UINT32 block_height)
{
    ci_sparse_array_int32_t* sa;

    if (width == 0 || height == 0 || block_width == 0 || block_height == 0) {
        return NULL;
    }
    if (block_width > ((CI_UINT32)~0U) / block_height / sizeof(CI_INT32)) {
        return NULL;
    }

    sa = (ci_sparse_array_int32_t*) ci_calloc(1,
            sizeof(ci_sparse_array_int32_t));
    sa->width = width;
    sa->height = height;
    sa->block_width = block_width;
    sa->block_height = block_height;
    sa->block_count_hor = ci_uint_ceildiv(width, block_width);
    sa->block_count_ver = ci_uint_ceildiv(height, block_height);
    if (sa->block_count_hor > ((CI_UINT32)~0U) / sa->block_count_ver) {
        ci_free(sa);
        return NULL;
    }
    sa->data_blocks = (CI_INT32**) ci_calloc(sizeof(CI_INT32*),
                      (size_t) sa->block_count_hor * sa->block_count_ver);
    if (sa->data_blocks == NULL) {
        ci_free(sa);
        return NULL;
    }

    return sa;
}

void ci_sparse_array_int32_free(ci_sparse_array_int32_t* sa)
{
    if (sa) {
        CI_UINT32 i;
        for (i = 0; i < sa->block_count_hor * sa->block_count_ver; i++) {
            if (sa->data_blocks[i]) {
                ci_free(sa->data_blocks[i]);
            }
        }
        ci_free(sa->data_blocks);
        ci_free(sa);
    }
}

CI_BOOL ci_sparse_array_is_region_valid(const ci_sparse_array_int32_t* sa,
        CI_UINT32 x0,
        CI_UINT32 y0,
        CI_UINT32 x1,
        CI_UINT32 y1)
{
    return !(x0 >= sa->width || x1 <= x0 || x1 > sa->width ||
             y0 >= sa->height || y1 <= y0 || y1 > sa->height);
}

static CI_BOOL ci_sparse_array_int32_read_or_write(
    const ci_sparse_array_int32_t* sa,
    CI_UINT32 x0,
    CI_UINT32 y0,
    CI_UINT32 x1,
    CI_UINT32 y1,
    CI_INT32* buf,
    CI_UINT32 buf_col_stride,
    CI_UINT32 buf_line_stride,
    CI_BOOL forgiving,
    CI_BOOL is_read_op)
{
    CI_UINT32 y, block_y;
    CI_UINT32 y_incr = 0;
    const CI_UINT32 block_width = sa->block_width;

    if (!ci_sparse_array_is_region_valid(sa, x0, y0, x1, y1)) {
        return forgiving;
    }

    block_y = y0 / sa->block_height;
    for (y = y0; y < y1; block_y ++, y += y_incr) {
        CI_UINT32 x, block_x;
        CI_UINT32 x_incr = 0;
        CI_UINT32 block_y_offset;
        y_incr = (y == y0) ? sa->block_height - (y0 % sa->block_height) :
                 sa->block_height;
        block_y_offset = sa->block_height - y_incr;
        y_incr = ci_uint_min(y_incr, y1 - y);
        block_x = x0 / block_width;
        for (x = x0; x < x1; block_x ++, x += x_incr) {
            CI_UINT32 j;
            CI_UINT32 block_x_offset;
            CI_INT32* src_block;
            x_incr = (x == x0) ? block_width - (x0 % block_width) : block_width;
            block_x_offset = block_width - x_incr;
            x_incr = ci_uint_min(x_incr, x1 - x);
            src_block = sa->data_blocks[block_y * sa->block_count_hor + block_x];
            if (is_read_op) {
                if (src_block == NULL) {
                    if (buf_col_stride == 1) {
                        CI_INT32* dest_ptr = buf + (y - y0) * (CI_SIZE_T)buf_line_stride +
                                              (x - x0) * buf_col_stride;
                        for (j = 0; j < y_incr; j++) {
                            memset(dest_ptr, 0, sizeof(CI_INT32) * x_incr);
                            dest_ptr += buf_line_stride;
                        }
                    } else {
                        CI_INT32* dest_ptr = buf + (y - y0) * (CI_SIZE_T)buf_line_stride +
                                              (x - x0) * buf_col_stride;
                        for (j = 0; j < y_incr; j++) {
                            CI_UINT32 k;
                            for (k = 0; k < x_incr; k++) {
                                dest_ptr[k * buf_col_stride] = 0;
                            }
                            dest_ptr += buf_line_stride;
                        }
                    }
                } else {
                    const CI_INT32* CI_RESTRICT src_ptr = src_block + block_y_offset *
                                                            (CI_SIZE_T)block_width + block_x_offset;
                    if (buf_col_stride == 1) {
                        CI_INT32* CI_RESTRICT dest_ptr = buf + (y - y0) * (CI_SIZE_T)buf_line_stride
                                                           +
                                                           (x - x0) * buf_col_stride;
                        if (x_incr == 4) {
                            /* Same code as general branch, but the compiler */
                            /* can have an efficient memcpy() */
                            (void)(x_incr); /* trick to silent cppcheck duplicateBranch warning */
                            for (j = 0; j < y_incr; j++) {
                                memcpy(dest_ptr, src_ptr, sizeof(CI_INT32) * x_incr);
                                dest_ptr += buf_line_stride;
                                src_ptr += block_width;
                            }
                        } else {
                            for (j = 0; j < y_incr; j++) {
                                memcpy(dest_ptr, src_ptr, sizeof(CI_INT32) * x_incr);
                                dest_ptr += buf_line_stride;
                                src_ptr += block_width;
                            }
                        }
                    } else {
                        CI_INT32* CI_RESTRICT dest_ptr = buf + (y - y0) * (CI_SIZE_T)buf_line_stride
                                                           +
                                                           (x - x0) * buf_col_stride;
                        if (x_incr == 1) {
                            for (j = 0; j < y_incr; j++) {
                                *dest_ptr = *src_ptr;
                                dest_ptr += buf_line_stride;
                                src_ptr += block_width;
                            }
                        } else if (y_incr == 1 && buf_col_stride == 2) {
                            CI_UINT32 k;
                            for (k = 0; k < (x_incr & ~3U); k += 4) {
                                dest_ptr[k * buf_col_stride] = src_ptr[k];
                                dest_ptr[(k + 1) * buf_col_stride] = src_ptr[k + 1];
                                dest_ptr[(k + 2) * buf_col_stride] = src_ptr[k + 2];
                                dest_ptr[(k + 3) * buf_col_stride] = src_ptr[k + 3];
                            }
                            for (; k < x_incr; k++) {
                                dest_ptr[k * buf_col_stride] = src_ptr[k];
                            }
                        } else if (x_incr >= 8 && buf_col_stride == 8) {
                            for (j = 0; j < y_incr; j++) {
                                CI_UINT32 k;
                                for (k = 0; k < (x_incr & ~3U); k += 4) {
                                    dest_ptr[k * buf_col_stride] = src_ptr[k];
                                    dest_ptr[(k + 1) * buf_col_stride] = src_ptr[k + 1];
                                    dest_ptr[(k + 2) * buf_col_stride] = src_ptr[k + 2];
                                    dest_ptr[(k + 3) * buf_col_stride] = src_ptr[k + 3];
                                }
                                for (; k < x_incr; k++) {
                                    dest_ptr[k * buf_col_stride] = src_ptr[k];
                                }
                                dest_ptr += buf_line_stride;
                                src_ptr += block_width;
                            }
                        } else {
                            /* General case */
                            for (j = 0; j < y_incr; j++) {
                                CI_UINT32 k;
                                for (k = 0; k < x_incr; k++) {
                                    dest_ptr[k * buf_col_stride] = src_ptr[k];
                                }
                                dest_ptr += buf_line_stride;
                                src_ptr += block_width;
                            }
                        }
                    }
                }
            } else {
                if (src_block == NULL) {
                    src_block = (CI_INT32*) ci_calloc(1,
                                                        (size_t) sa->block_width * sa->block_height * sizeof(CI_INT32));
                    if (src_block == NULL) {
                        return CI_FALSE;
                    }
                    sa->data_blocks[block_y * sa->block_count_hor + block_x] = src_block;
                }

                if (buf_col_stride == 1) {
                    CI_INT32* CI_RESTRICT dest_ptr = src_block + block_y_offset *
                                                       (CI_SIZE_T)block_width + block_x_offset;
                    const CI_INT32* CI_RESTRICT src_ptr = buf + (y - y0) *
                                                            (CI_SIZE_T)buf_line_stride + (x - x0) * buf_col_stride;
                    if (x_incr == 4) {
                        /* Same code as general branch, but the compiler */
                        /* can have an efficient memcpy() */
                        (void)(x_incr); /* trick to silent cppcheck duplicateBranch warning */
                        for (j = 0; j < y_incr; j++) {
                            memcpy(dest_ptr, src_ptr, sizeof(CI_INT32) * x_incr);
                            dest_ptr += block_width;
                            src_ptr += buf_line_stride;
                        }
                    } else {
                        for (j = 0; j < y_incr; j++) {
                            memcpy(dest_ptr, src_ptr, sizeof(CI_INT32) * x_incr);
                            dest_ptr += block_width;
                            src_ptr += buf_line_stride;
                        }
                    }
                } else {
                    CI_INT32* CI_RESTRICT dest_ptr = src_block + block_y_offset *
                                                       (CI_SIZE_T)block_width + block_x_offset;
                    const CI_INT32* CI_RESTRICT src_ptr = buf + (y - y0) *
                                                            (CI_SIZE_T)buf_line_stride + (x - x0) * buf_col_stride;
                    if (x_incr == 1) {
                        for (j = 0; j < y_incr; j++) {
                            *dest_ptr = *src_ptr;
                            src_ptr += buf_line_stride;
                            dest_ptr += block_width;
                        }
                    } else if (x_incr >= 8 && buf_col_stride == 8) {
                        for (j = 0; j < y_incr; j++) {
                            CI_UINT32 k;
                            for (k = 0; k < (x_incr & ~3U); k += 4) {
                                dest_ptr[k] = src_ptr[k * buf_col_stride];
                                dest_ptr[k + 1] = src_ptr[(k + 1) * buf_col_stride];
                                dest_ptr[k + 2] = src_ptr[(k + 2) * buf_col_stride];
                                dest_ptr[k + 3] = src_ptr[(k + 3) * buf_col_stride];
                            }
                            for (; k < x_incr; k++) {
                                dest_ptr[k] = src_ptr[k * buf_col_stride];
                            }
                            src_ptr += buf_line_stride;
                            dest_ptr += block_width;
                        }
                    } else {
                        /* General case */
                        for (j = 0; j < y_incr; j++) {
                            CI_UINT32 k;
                            for (k = 0; k < x_incr; k++) {
                                dest_ptr[k] = src_ptr[k * buf_col_stride];
                            }
                            src_ptr += buf_line_stride;
                            dest_ptr += block_width;
                        }
                    }
                }
            }
        }
    }

    return CI_TRUE;
}

CI_BOOL ci_sparse_array_int32_read(const ci_sparse_array_int32_t* sa,
                                     CI_UINT32 x0,
                                     CI_UINT32 y0,
                                     CI_UINT32 x1,
                                     CI_UINT32 y1,
                                     CI_INT32* dest,
                                     CI_UINT32 dest_col_stride,
                                     CI_UINT32 dest_line_stride,
                                     CI_BOOL forgiving)
{
    return ci_sparse_array_int32_read_or_write(
               (ci_sparse_array_int32_t*)sa, x0, y0, x1, y1,
               dest,
               dest_col_stride,
               dest_line_stride,
               forgiving,
               CI_TRUE);
}

CI_BOOL ci_sparse_array_int32_write(ci_sparse_array_int32_t* sa,
                                      CI_UINT32 x0,
                                      CI_UINT32 y0,
                                      CI_UINT32 x1,
                                      CI_UINT32 y1,
                                      const CI_INT32* src,
                                      CI_UINT32 src_col_stride,
                                      CI_UINT32 src_line_stride,
                                      CI_BOOL forgiving)
{
    return ci_sparse_array_int32_read_or_write(sa, x0, y0, x1, y1,
            (CI_INT32*)src,
            src_col_stride,
            src_line_stride,
            forgiving,
            CI_FALSE);
}
