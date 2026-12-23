[![MIT License badge](https://img.shields.io/badge/license-MIT-green.svg)](https://github.com/marmakoide/bmp_write/blob/master/LICENSE)

# bmp_write

A small, lightweight C library to write pixel framebuffers to Windows bitmap (BMP) files. It is also C++ compatible.

This project is licensed under the MIT License.

## Requirements

* A C99 compiler (uses `<stdint.h>`)
* An implementation of the C standard library

## Installation

Simply copy `bmp_write.h` and its corresponding source file (e.g., `bmp_write.c`) into your project and compile it along with your code.

## Usage

Here is how you can write an in-memory pixel buffer to a BMP file:

```c
#include <stdint.h>
#include "bmp_write.h"

int main(void) {
    /* Example 320x240 framebuffer in 32-bit ARGB8888 format */
    uint8_t framebuffer[320 * 240 * 4];

    enum bmp_write_ReturnCode ret = bmp_write(
        "output.bmp",
        framebuffer,
        (bmp_write_ImageFormat) {
            .pixel_format = bmp_write_32BPP_ARGB8888,
            .width        = 320,
            .height       = 240
        }
    );
    if (ret != bmp_write_SUCCESS) {
        /* Handle error */
    }

    return 0;
}
```

And that's it! `bmp_write` does only one thing with one function.

### Supported Pixel Formats

The `pixel_format` field of `bmp_write_ImageFormat` supports the following formats:

* `bmp_write_32BPP_ARGB8888`
* `bmp_write_24BPP_RGB888`
* `bmp_write_16BPP_RGB555`
* `bmp_write_16BPP_RGB565`

### Row Pitch (Stride)

The `pitch` field specifies the row stride (number of bytes per row) of the source framebuffer. If `pitch` is set to `0`, the stride is computed automatically assuming a contiguous framebuffer with no row padding.

### Return Codes

The `bmp_write` function returns an `enum bmp_write_ReturnCode`:

* `bmp_write_SUCCESS` (0): The BMP file was written successfully.
* `bmp_write_FOPEN_FAILURE` (1): The output file could not be opened.
* `bmp_write_FWRITE_FAILURE` (2): Writing the BMP header or pixel data failed.

## Authors

* **Alexandre Devert** - *Initial work* - [marmakoide](https://github.com/marmakoide)

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
