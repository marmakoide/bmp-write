#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include "bmp_write.h"


void
generate_rgb16(
    const char* path
) {
     // Allocate picture data
    uint16_t* framebuffer = (uint16_t*)malloc(255 * 255 * 2);
    if (!framebuffer) {
        fprintf(stderr, "Could not allocate memory for picture\n");
        return;
    }

    // Generate the picture data
    uint16_t* pixel = framebuffer;
    for(uint32_t i = 0; i < 255; ++i)
        for(uint32_t j = 0; j < 255; ++j, pixel += 1) {
            uint32_t g = j << 8;
            g *= 64;
            g /= 255;
            g >>= 8;

            uint32_t r = i << 8;
            r *= 32;
            r /= 255;
            r >>= 8;

            *pixel = ((uint16_t)g) << 5 | ((uint16_t)r) << 11;
        }

    // Write the picture
    int ret = bmp_write(
        path,
        (uint8_t*)framebuffer,
        (bmp_write_ImageFormat) {
            .width = 255,
            .height = 255,
            .pixel_format = bmp_write_16BPP_RGB565
        }
    );

    if (ret)
        fprintf(stderr, "Could not write picture : %s\n", strerror(errno));

    // Deallocate
    free(framebuffer);
}


void
generate_rgb15(
    const char* path
) {
     // Allocate picture data
    uint16_t* framebuffer = (uint16_t*)malloc(255 * 255 * 2);
    if (!framebuffer) {
        fprintf(stderr, "Could not allocate memory for picture\n");
        return;
    }

    // Generate the picture data
    uint16_t* pixel = framebuffer;
    for(uint32_t i = 0; i < 255; ++i)
        for(uint32_t j = 0; j < 255; ++j, pixel += 1) {
            uint32_t g = j << 8;
            g *= 32;
            g /= 255;
            g >>= 8;

            uint32_t r = i << 8;
            r *= 32;
            r /= 255;
            r >>= 8;

            *pixel = ((uint16_t)g) << 5 |  ((uint16_t)r) << 10;
        }

    // Write the picture
    int ret = bmp_write(
        path,
        (uint8_t*)framebuffer,
        (bmp_write_ImageFormat) {
            .width = 255,
            .height = 255,
            .pixel_format = bmp_write_16BPP_RGB555
        }
    );

    if (ret)
        fprintf(stderr, "Could not write picture : %s\n", strerror(errno));

    // Deallocate
    free(framebuffer);
}


void
generate_rgb24(
    const char* path
) {
     // Allocate picture data
    uint8_t* framebuffer = (uint8_t*)malloc(255 * 255 * 3);
    if (!framebuffer) {
        fprintf(stderr, "Could not allocate memory for picture\n");
        return;
    }

    // Generate the picture data
    uint8_t* pixel = framebuffer;
    for(uint32_t i = 0; i < 255; ++i)
        for(uint32_t j = 0; j < 255; ++j, pixel += 3) {
            pixel[0] = 0;
            pixel[1] = j;
            pixel[2] = i;
        }

    // Write the picture
    int ret = bmp_write(
        path,
        (uint8_t*)framebuffer,
        (bmp_write_ImageFormat) {
            .width = 255,
            .height = 255,
            .pixel_format = bmp_write_24BPP_RGB888
        }
    );

    if (ret)
        fprintf(stderr, "Could not write picture : %s\n", strerror(errno));

    // Deallocate
    free(framebuffer);
}


void
generate_argb32(
    const char* path
) {
     // Allocate picture data
    uint32_t* framebuffer = (uint32_t*)malloc(255 * 255 * 4);
    if (!framebuffer) {
        fprintf(stderr, "Could not allocate memory for picture\n");
        return;
    }

    // Generate the picture data
    uint32_t* pixel = framebuffer;
    for(uint32_t i = 0; i < 255; ++i) 
        for(uint32_t j = 0; j < 255; ++j, ++pixel)
            *pixel = (0xff << 24) | (i << 16) | (j << 8);

    // Write the picture
    int ret = bmp_write(
        path,
        (uint8_t*)framebuffer,
        (bmp_write_ImageFormat) {
            .width = 255,
            .height = 255,
            .pixel_format = bmp_write_32BPP_ARGB8888
        }
    );

    if (ret)
        fprintf(stderr, "Could not write picture : %s\n", strerror(errno));

    // Deallocate
    free(framebuffer);
}


int
main(int argc, char* argv[]) {
    printf("ARGB32 output\n");
    generate_argb32("out-argb32.bmp");

    printf("RGB24 output\n");
    generate_rgb24("out-rgb24.bmp");

    printf("RGB16 output\n");
    generate_rgb16("out-rgb16.bmp");

    printf("RGB15 output\n");
    generate_rgb15("out-rgb15.bmp");

    return EXIT_SUCCESS;
}
