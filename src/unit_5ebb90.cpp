#include <stdio.h>
#include <string.h>
extern "C" {
#include "../third_party/jpeg-6b/jpeglib.h"
}

// Unit 0x5ebb90-0x5ec1f3: the game's JPEG front end, linked between libjpeg's jmemnobs and jutils.
// Screen grab -> JPEG (into a memory buffer or a file) and JPEG (memory) -> raster, through jpeg
// source/destination managers over one 0x32000-byte staging buffer. Placeholder names.

struct CImage_5eb { int field_0; int width; int height; int field_c; int field_10; unsigned char* pixels; };
struct CRaster_5eb { char field_0[0x23]; unsigned char format; };
struct CRGBA_5eb { unsigned char r, g, b, a; };

extern JOCTET g_c5db20[0x32000];   // 0xc5db20 staging buffer
extern char** g_c8fb20;            // 0xc8fb20 memory destination: the caller's buffer
extern unsigned int g_c8fb24;      // 0xc8fb24 memory destination: its size
extern unsigned int g_c8fb28;      // 0xc8fb28 memory destination: bytes written
extern char* g_c339d0;             // 0xc339d0 memory source
static int g_c5d114;               // 0xc5d114 memory source: read offset
extern int g_c5d118;               // 0xc5d118 file handle
extern int* g_c5d110;              // 0xc5d110 raster pixel write pointer
extern JSAMPLE g_c5d120[];         // 0xc5d120 decoded scanline (RGB_PIXELSIZE 4)

int Func_5488a0(const char* name, const char* mode);  // 0x5488a0
int Func_5488f0(int f, void* buf, int size);          // 0x5488f0
int Func_548910(int f, const void* buf, int size);    // 0x548910
int Func_548930(int f, long offset, int origin);      // 0x548930
int Func_548970(int f);                               // 0x548970
CImage_5eb* Func_637980(void* camera);                // 0x637980
int Func_836f90(CImage_5eb* image);                   // 0x836f90
int Func_837f90(CRGBA_5eb* rgba, int format);         // 0x837f90

// 0x5ebb90
void Func_5ebb90(j_decompress_ptr cinfo) {}

// 0x5ebba0
void Func_5ebba0(j_decompress_ptr cinfo) {}

// 0x5ebbb0
void Func_5ebbb0(j_compress_ptr cinfo) {
    cinfo->dest->next_output_byte = g_c5db20;
    cinfo->dest->free_in_buffer = 0x32000;
}

// 0x5ebbd0
boolean Func_5ebbd0(j_compress_ptr cinfo) {
    if (g_c8fb28 + 0x32000 < g_c8fb24) {
        memcpy(*g_c8fb20 + g_c8fb28, g_c5db20, 0x32000);
        g_c8fb28 += 0x32000;
    }
    cinfo->dest->next_output_byte = g_c5db20;
    cinfo->dest->free_in_buffer = 0x32000;
    return TRUE;
}

// 0x5ebc30
void Func_5ebc30(j_compress_ptr cinfo) {
    int n = cinfo->dest->next_output_byte - g_c5db20;
    if (g_c8fb28 + n < g_c8fb24) {
        memcpy(*g_c8fb20 + g_c8fb28, g_c5db20, n);
        g_c8fb28 += 0x32000;  // sic: the full buffer size, not n
    }
}

// 0x5ebc80
boolean Func_5ebc80(j_decompress_ptr cinfo) {
    memcpy(g_c5db20, g_c339d0 + g_c5d114, 0x32000);
    cinfo->src->next_input_byte = g_c5db20;
    cinfo->src->bytes_in_buffer = 0x32000;
    g_c5d114 += 0x32000;
    return TRUE;
}

// 0x5ebcd0
void Func_5ebcd0(j_decompress_ptr cinfo, long num_bytes) {}

// 0x5ebce0
boolean Func_5ebce0(j_decompress_ptr cinfo) {
    int n = Func_5488f0(g_c5d118, g_c5db20, 0x32000);
    if (n <= 0)
        return FALSE;
    cinfo->src->next_input_byte = g_c5db20;
    cinfo->src->bytes_in_buffer = n;
    return TRUE;
}

// 0x5ebd20
void Func_5ebd20(j_decompress_ptr cinfo, long num_bytes) { Func_548930(g_c5d118, num_bytes, 1); }

// 0x5ebd40
void Func_5ebd40(j_compress_ptr cinfo) {
    cinfo->dest->next_output_byte = g_c5db20;
    cinfo->dest->free_in_buffer = 0x32000;
}

// 0x5ebd60
boolean Func_5ebd60(j_compress_ptr cinfo) {
    Func_548910(g_c5d118, g_c5db20, 0x32000);
    cinfo->dest->next_output_byte = g_c5db20;
    cinfo->dest->free_in_buffer = 0x32000;
    return TRUE;
}

// 0x5ebda0
void Func_5ebda0(j_compress_ptr cinfo) {
    int n = cinfo->dest->next_output_byte - g_c5db20;
    if (n > 0)
        Func_548910(g_c5d118, g_c5db20, n);
}

// 0x5ebdd0
void Func_5ebdd0(void* camera, jpeg_destination_mgr* dest) {
    struct jpeg_compress_struct cinfo;
    struct jpeg_error_mgr jerr;
    CImage_5eb* image = Func_637980(camera);
    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_compress(&cinfo);
    cinfo.in_color_space = JCS_RGB;
    jpeg_set_defaults(&cinfo);
    cinfo.image_width = image->width;
    cinfo.image_height = image->height;
    cinfo.input_components = 4;
    cinfo.dct_method = JDCT_FLOAT;
    cinfo.dest = dest;
    jpeg_start_compress(&cinfo, TRUE);
    unsigned char* pixels = image->pixels;
    JSAMPROW row = pixels;
    for (int y = 0; cinfo.next_scanline < cinfo.image_height; y++) {
        row = pixels + image->width * y * 4;
        if (jpeg_write_scanlines(&cinfo, &row, 1) != 1)
            break;
    }
    jpeg_finish_compress(&cinfo);
    jpeg_destroy_compress(&cinfo);
    Func_836f90(image);
}

// 0x5ebee0
bool Func_5ebee0(CRaster_5eb* raster, int a1, unsigned int start, unsigned int end) {
    for (unsigned int i = start; i < end; i++) {
        CRGBA_5eb c;
        c.r = g_c5d120[i * 4];
        c.g = g_c5d120[i * 4 + 1];
        c.b = g_c5d120[i * 4 + 2];
        c.a = 0xff;
        *g_c5d110++ = Func_837f90(&c, raster->format << 8);
    }
    return true;
}

// 0x5ebf60
bool Func_5ebf60(CRaster_5eb* raster, jpeg_source_mgr* src) {
    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr jerr;
    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);
    cinfo.src = src;
    if (jpeg_read_header(&cinfo, TRUE) != JPEG_HEADER_OK) {
        jpeg_destroy_decompress(&cinfo);
        return false;
    }
    cinfo.dct_method = JDCT_FLOAT;
    if (!jpeg_start_decompress(&cinfo)) {
        jpeg_destroy_decompress(&cinfo);
        return false;
    }
    bool ok = false;
    while (cinfo.output_scanline < cinfo.output_height) {
        JSAMPROW row = g_c5d120;
        if (jpeg_read_scanlines(&cinfo, &row, 1) != 1) {
            ok = false;
            break;
        }
        ok = true;
        for (unsigned int x = 64; x < 576; x++) {
            CRGBA_5eb c;
            c.r = g_c5d120[x * 4];
            c.g = g_c5d120[x * 4 + 1];
            c.b = g_c5d120[x * 4 + 2];
            c.a = 0xff;
            *g_c5d110++ = Func_837f90(&c, raster->format << 8);
        }
    }
    jpeg_destroy_decompress(&cinfo);
    return ok;
}

// 0x5ec0c0
void Func_5ec0c0(void* camera, char** buffer, unsigned int* size) {
    struct jpeg_destination_mgr dest;
    g_c8fb20 = buffer;
    g_c8fb24 = *size;
    g_c8fb28 = 0;
    dest.init_destination = Func_5ebbb0;
    dest.empty_output_buffer = Func_5ebbd0;
    dest.term_destination = Func_5ebc30;
    Func_5ebdd0(camera, &dest);
    *size = g_c8fb28;
}

// 0x5ec120
bool Func_5ec120(CRaster_5eb* raster, char* buffer) {
    struct jpeg_source_mgr src;
    if (!buffer)
        return false;
    g_c5d114 = 0;
    memcpy(g_c5db20, g_c339d0, 0x32000);
    src.init_source = Func_5ebb90;
    src.fill_input_buffer = Func_5ebc80;
    src.skip_input_data = Func_5ebcd0;
    src.resync_to_restart = jpeg_resync_to_restart;
    src.term_source = Func_5ebba0;
    src.next_input_byte = g_c5db20;
    Func_5ebf60(raster, &src);
    return true;
}

// 0x5ec1a0
void Func_5ec1a0(void* camera, const char* path) {
    struct jpeg_destination_mgr dest;
    g_c5d118 = Func_5488a0(path, "wb");
    if (g_c5d118 > 0) {
        dest.init_destination = Func_5ebd40;
        dest.empty_output_buffer = Func_5ebd60;
        dest.term_destination = Func_5ebda0;
        Func_5ebdd0(camera, &dest);
        Func_548970(g_c5d118);
    }
}
