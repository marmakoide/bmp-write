/*
 * Copyright (c) 2026 Alexandre Devert <alexandre.devert@algokhod.com>
 *
 * bmp_write is free software; you can redistribute it and/or modify it under the 
 * terms of the MIT license. See LICENSE for details.
 */

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "bmp_write.h"


static inline void
write_le16(
    uint8_t* dst,
    uint16_t val
) {
    uint8_t bytes[2] = {
        (uint8_t)(val & 0xff),
        (uint8_t)((val >> 8) & 0xff)
    };
    memcpy(dst, bytes, 2);
}


static inline
void write_le32(
    uint8_t* dst,
    uint32_t val
) {
    uint8_t bytes[4] = {
        (uint8_t)(val & 0xff),
        (uint8_t)((val >>  8) & 0xff),
        (uint8_t)((val >> 16) & 0xff),
        (uint8_t)((val >> 24) & 0xff)
    };
    memcpy(dst, bytes, 4);
}


enum bmp_write_ReturnCode
bmp_write(
    const char* path,
    const uint8_t* data,
    bmp_write_ImageFormat image_format
) {
    assert(path);
    assert(data);

    int ret = bmp_write_SUCCESS;

    // Compute bytes per pixels
    uint32_t bytes_per_pixels;
    switch(image_format.pixel_format) {
        case bmp_write_32BPP_ARGB8888:
            bytes_per_pixels = 4;
            break;
        
        case bmp_write_24BPP_RGB888:
            bytes_per_pixels = 3;
            break;
        
        case bmp_write_16BPP_RGB555:
        case bmp_write_16BPP_RGB565:
            bytes_per_pixels = 2;
            break;
    }

    /*
      Computes pitch if it was not specified, assuming continuous pixels data with no padding
      Avoid using a general case multiplication, compiler should hopefully generate a bit shift
     */
    uint32_t pitch = image_format.pitch;
    if (pitch == 0) {
        pitch = image_format.width;

        switch(image_format.pixel_format) {
            case bmp_write_32BPP_ARGB8888:
                pitch *= 4;
                break;

            case bmp_write_24BPP_RGB888:
                pitch *= 3;
                break;

            case bmp_write_16BPP_RGB555:
            case bmp_write_16BPP_RGB565:
                pitch *= 2;
                break;
        }
    }

    // Compute file size
    uint32_t pad_size = (4 - (bytes_per_pixels * image_format.width) % 4) % 4;
    uint32_t data_size = (bytes_per_pixels * image_format.width + pad_size) * image_format.height;

    uint32_t header_size;
    switch(image_format.pixel_format) {
        case bmp_write_32BPP_ARGB8888:
        case bmp_write_24BPP_RGB888:
        case bmp_write_16BPP_RGB555:
            header_size = 54;
            break;

        case bmp_write_16BPP_RGB565:
            header_size = 66;
            break;
    }

    uint32_t file_size = header_size + data_size;

    // Setup the BMP header
    uint8_t header_data[66];
 
    uint32_t compression_method;
    switch(image_format.pixel_format) {
        case bmp_write_32BPP_ARGB8888:
        case bmp_write_24BPP_RGB888:
        case bmp_write_16BPP_RGB555:
            compression_method = 0;
            break;

        case bmp_write_16BPP_RGB565:
            compression_method = 3;
            break;
    }

    *(char*)(header_data + 0) = 'B';
    *(char*)(header_data + 1) = 'M';

    write_le32(header_data + 2, file_size);
    write_le16(header_data + 6, 0);
    write_le32(header_data + 10, header_size);
    write_le32(header_data + 14, 40);
    write_le32(header_data + 18, image_format.width);
    write_le32(header_data + 22, (uint32_t)(-(int32_t)image_format.height));
    write_le16(header_data + 26, 1);
    write_le16(header_data + 28, 8 * bytes_per_pixels);
    write_le32(header_data + 30, compression_method);
    write_le32(header_data + 34, data_size);
    write_le32(header_data + 38, 0x00000b13);
    write_le32(header_data + 42, 0x00000b13);
    write_le32(header_data + 46, 0);
    write_le32(header_data + 50, 0);

    switch(image_format.pixel_format) {
        case bmp_write_32BPP_ARGB8888:
        case bmp_write_24BPP_RGB888:
        case bmp_write_16BPP_RGB555:
            break;

        case bmp_write_16BPP_RGB565:
            write_le32(header_data + 54, 0x0000f800); // Red mask   (bits 11-15)
            write_le32(header_data + 58, 0x000007e0); // Green mask (bits 5-10)
            write_le32(header_data + 62, 0x0000001f); // Blue mask  (bits 0-4)
            break;
    }

    // Open output file
    FILE* f = fopen(path, "wb");
    if (!f) {
        ret = bmp_write_FOPEN_FAILURE;
        goto on_failure;
    }

    // Write the BMP header
    if (!fwrite(header_data, header_size, 1, f)) {
        ret = bmp_write_FWRITE_FAILURE;
        goto on_failure;
    }

    // Write the pixel data
    uint32_t pad_data = 0;
    size_t pixel_row_size = image_format.width * bytes_per_pixels;

    const uint8_t* pixel_row = data;
    for(uint16_t i = image_format.height; i != 0; --i, pixel_row += pitch) {
        if (!fwrite(pixel_row, pixel_row_size, 1, f)) {
            ret = bmp_write_FWRITE_FAILURE;
            goto on_failure;
        }
        if (pad_size)
            if (!fwrite(&pad_data, pad_size, 1, f)) {
                ret = bmp_write_FWRITE_FAILURE;
                goto on_failure;
            }
    }

    // Job done
on_failure:
    if (f)
        fclose(f);

    return ret;
}
