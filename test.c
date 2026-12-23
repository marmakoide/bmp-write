#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include "bmp_write.h"


static const uint16_t width = 256;
static const uint16_t height = 256;


void
render_rgb565(
    uint8_t* framebuffer
) {
    uint16_t* pixel = (uint16_t*)framebuffer;
    for(uint32_t i = 0; i < width; ++i)
        for(uint32_t j = 0; j < height; ++j, pixel += 1) {
            uint32_t g = j >> 2;
            uint32_t r = i >> 3;

            *pixel = ((uint16_t)g) << 5 | ((uint16_t)r) << 11;
        }
}


void
render_rgb555(
    uint8_t* framebuffer
) {
    uint16_t* pixel = (uint16_t*)framebuffer;
    for(uint32_t i = 0; i < width; ++i)
        for(uint32_t j = 0; j < height; ++j, pixel += 1) {
            uint32_t g = j >> 3;
            uint32_t r = i >> 3;

            *pixel = ((uint16_t)g) << 5 |  ((uint16_t)r) << 10;
        }
}


void
render_rgb888(
    uint8_t* framebuffer
) {
    uint8_t* pixel = framebuffer;
    for(uint32_t i = 0; i < width; ++i)
        for(uint32_t j = 0; j < height; ++j, pixel += 3) {
            pixel[0] = 0;
            pixel[1] = j;
            pixel[2] = i;
        }
}


void
render_argb8888(
    uint8_t* framebuffer
) {
    uint32_t* pixel = (uint32_t*)framebuffer;
    for(uint32_t i = 0; i < width; ++i) 
        for(uint32_t j = 0; j < height; ++j, ++pixel)
            *pixel = (0xff << 24) | (i << 16) | (j << 8);
}


typedef struct {
    const char* name;
    uint8_t bpp;
    enum bmp_write_PixelFormat pixel_format;
    void (*draw_func)(uint8_t*);
} Test;


const Test
test_list[] = {
    { "rgb555",  2, bmp_write_16BPP_RGB555,   render_rgb555   },
    { "rgb565",  2, bmp_write_16BPP_RGB565,   render_rgb565   },
    { "rgb888",  3, bmp_write_24BPP_RGB888,   render_rgb888   },
    { "rgb8888", 4, bmp_write_32BPP_ARGB8888, render_argb8888 },
    { 0 }
};


typedef struct {
    uint16_t w;
    uint16_t h;
} Dimension;

const Dimension
dimension_list[] = {
    { width - 0, height - 0 },
    { width - 1, height - 1 },
    { width - 2, height - 2 },
    { width - 3, height - 3 },
    { 0, 0 }
};

int
main(int argc, char* argv[]) {
    char path[1024];

    for(const Test* test = test_list; test->draw_func; ++test) {
        // Allocate
        size_t size = width;
        size *= height;
        size *= test->bpp;

        uint8_t* framebuffer = (uint8_t*)malloc(size);
        if (!framebuffer)
            fprintf(stderr, "Could not allocate memory for picture\n");

        // Draw to the framebuffer
        test->draw_func(framebuffer);

        // Write the pictures
        for(const Dimension* dimension = dimension_list; dimension->w; ++dimension) {
            snprintf(
                path,
                sizeof(path),
                "out-%ux%u-%s.bmp",
                dimension->w,
                dimension->h,
                test->name
            );

            int ret = bmp_write(
                path,
                framebuffer,
                (bmp_write_ImageFormat) {
                    .width = dimension->w,
                    .height = dimension->h,
                    .pixel_format = test->pixel_format,
                    .pitch = test->bpp * width
                }
            );

            if (ret)
                fprintf(stderr, "Could not write picture %s : %s\n", path, strerror(errno));
        }

        // Deallocate
        free(framebuffer);        
    }

    return EXIT_SUCCESS;
}
