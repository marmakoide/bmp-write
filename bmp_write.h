/*
 * Copyright (c) 2026 Alexandre Devert <alexandre.devert@algokhod.com>
 *
 * bmp_write is free software; you can redistribute it and/or modify it under the 
 * terms of the MIT license. See LICENSE for details.
 */

#ifndef ALGOKHOD_BMP_WRITE_H
#define ALGOKHOD_BMP_WRITE_H


#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>


enum bmp_write_PixelFormat {
    bmp_write_32BPP_ARGB8888 = 0,
    bmp_write_24BPP_RGB888,
    bmp_write_16BPP_RGB555,
    bmp_write_16BPP_RGB565
};


typedef struct {
    enum bmp_write_PixelFormat pixel_format;
    uint16_t width;
    uint16_t height;
    uint32_t pitch;
} bmp_write_ImageFormat;


enum bmp_write_ReturnCode {
    bmp_write_SUCCESS = 0,
    bmp_write_FOPEN_FAILURE = 1,
    bmp_write_FWRITE_FAILURE = 2
};


/// @brief Writes a pixel framebuffer to a Windows bitmap (BMP) file.
///
/// @param path Null-terminated path to the output BMP file.
/// @param data Pointer to the source pixel buffer.
/// @param image_format Dimensions, pixel format, and row stride of the source image. If
///        `pitch` is `0`, the stride is computed automatically assuming a contiguous framebuffer
///        with no row padding.
///
/// @return `bmp_write_SUCCESS` on success, `bmp_write_FOPEN_FAILURE` if the file cannot be
///         opened, or `bmp_write_FWRITE_FAILURE` if writing the header or pixel data fails.

extern enum bmp_write_ReturnCode
bmp_write(
    const char* path,
    const uint8_t* data,
    bmp_write_ImageFormat image_format
);


#ifdef __cplusplus 
}
#endif


#endif /* ALGOKHOD_BMP_WRITE_H */