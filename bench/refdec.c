// refdec: decode JPEG to binary PPM using libjpeg(-turbo), print decode time.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <jpeglib.h>
int main(int argc, char** argv) {
    FILE* f = fopen(argv[1], "rb");
    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr jerr;
    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);
    jpeg_stdio_src(&cinfo, f);
    jpeg_read_header(&cinfo, TRUE);
    cinfo.out_color_space = JCS_RGB;
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    jpeg_start_decompress(&cinfo);
    int rowstride = cinfo.output_width * 3;
    unsigned char* buf = malloc(rowstride * cinfo.output_height);
    while (cinfo.output_scanline < cinfo.output_height) {
        JSAMPROW row = buf + cinfo.output_scanline * rowstride;
        jpeg_read_scanlines(&cinfo, &row, 1);
    }
    jpeg_finish_decompress(&cinfo);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double ms = (t1.tv_sec - t0.tv_sec) * 1000.0 + (t1.tv_nsec - t0.tv_nsec) / 1e6;
    fprintf(stderr, "decode: %.0fms\n", ms);
    if (argc > 2) {
        FILE* o = fopen(argv[2], "wb");
        fprintf(o, "P6\n%d %d\n255\n", cinfo.output_width, cinfo.output_height);
        fwrite(buf, 1, rowstride * cinfo.output_height, o);
        fclose(o);
    }
    jpeg_destroy_decompress(&cinfo);
    fclose(f);
    return 0;
}
