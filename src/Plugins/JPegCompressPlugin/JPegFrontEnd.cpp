// Boundary: proof: the JPEG front end calls the libjpeg source and destination managers (third_party/jpeg-6b); objmap medium.
#include <stdio.h>
#include <string.h>
#include "RGBA.h"
#include "RwImage.h"
#include "RwRaster.h"
extern "C" {
#include "../../../third_party/jpeg-6b/jpeglib.h"
}
#include "rw_api.h"
#include "RpMaterial.h" // RwRGBA
#include "MenuMgr.h"
#include "JPegFrontEnd.h"

// Unit 0x5ebb90-0x5ec1f3: the game's JPEG front end, linked between libjpeg's jmemnobs and jutils.
// Screen grab -> JPEG (into a memory buffer or a file) and JPEG (memory) -> raster, through jpeg
// source/destination managers over one 0x32000-byte staging buffer. Placeholder names.


JOCTET gJpegStagingBuffer[0x32000]; // 0xc5db20 staging buffer
char** gJpegMemDest; // 0xc8fb20 memory destination: the caller's buffer
unsigned int gJpegMemDestSize; // 0xc8fb24 memory destination: its size
unsigned int gJpegMemDestWritten; // 0xc8fb28 memory destination: bytes written
static int gJpegMemSrcOffset;             // 0xc5d114 memory source: read offset
FILE* gJpegFile; // 0xc5d118 file handle
int* gJpegPixelPtr; // 0xc5d110 raster pixel write pointer
JSAMPLE gJpegScanline[640 * 4]; // 0xc5d120 decoded scanline (RGB_PIXELSIZE 4; 640 pixels: peek, the next global starts at 0xc5db20 = +0xa00)

FILE* FileOpen(const char* name, const char* mode); // 0x5488a0 (Pad.cpp)
int FileRead(FILE* f, void* buf, int size);         // 0x5488f0
int FileWrite(FILE* f, const void* buf, int size);  // 0x548910
bool FileSeek(FILE* f, int offset, int origin);     // 0x548930
int FileClose(FILE* f);                             // 0x548970
struct RwCamera;
RwImage* RsGrabScreen(RwCamera* camera);            // 0x637980

// 0x5ebb90
void Func_5ebb90(j_decompress_ptr cinfo) {}

// 0x5ebba0
void Func_5ebba0(j_decompress_ptr cinfo) {}

// 0x5ebbb0
void Func_5ebbb0(j_compress_ptr cinfo) {
    cinfo->dest->next_output_byte = gJpegStagingBuffer;
    cinfo->dest->free_in_buffer = 0x32000;
}

// 0x5ebbd0
boolean Func_5ebbd0(j_compress_ptr cinfo) {
    if (gJpegMemDestWritten + 0x32000 < gJpegMemDestSize) {
        memcpy(*gJpegMemDest + gJpegMemDestWritten, gJpegStagingBuffer, 0x32000);
        gJpegMemDestWritten += 0x32000;
    }
    cinfo->dest->next_output_byte = gJpegStagingBuffer;
    cinfo->dest->free_in_buffer = 0x32000;
    return TRUE;
}

// 0x5ebc30
void Func_5ebc30(j_compress_ptr cinfo) {
    int n = cinfo->dest->next_output_byte - gJpegStagingBuffer;
    if (gJpegMemDestWritten + n < gJpegMemDestSize) {
        memcpy(*gJpegMemDest + gJpegMemDestWritten, gJpegStagingBuffer, n);
        gJpegMemDestWritten += 0x32000; // sic: the full buffer size, not n
    }
}

// 0x5ebc80
boolean Func_5ebc80(j_decompress_ptr cinfo) {
    memcpy(gJpegStagingBuffer, gMenu.m_pJpegSource + gJpegMemSrcOffset, 0x32000);
    cinfo->src->next_input_byte = gJpegStagingBuffer;
    cinfo->src->bytes_in_buffer = 0x32000;
    gJpegMemSrcOffset += 0x32000;
    return TRUE;
}

// 0x5ebcd0
void Func_5ebcd0(j_decompress_ptr cinfo, long num_bytes) {}

// 0x5ebce0
boolean Func_5ebce0(j_decompress_ptr cinfo) {
    int n = FileRead(gJpegFile, gJpegStagingBuffer, 0x32000);
    if (n <= 0)
        return FALSE;
    cinfo->src->next_input_byte = gJpegStagingBuffer;
    cinfo->src->bytes_in_buffer = n;
    return TRUE;
}

// 0x5ebd20
void Func_5ebd20(j_decompress_ptr cinfo, long num_bytes) { FileSeek(gJpegFile, num_bytes, 1); }

// 0x5ebd40
void Func_5ebd40(j_compress_ptr cinfo) {
    cinfo->dest->next_output_byte = gJpegStagingBuffer;
    cinfo->dest->free_in_buffer = 0x32000;
}

// 0x5ebd60
boolean Func_5ebd60(j_compress_ptr cinfo) {
    FileWrite(gJpegFile, gJpegStagingBuffer, 0x32000);
    cinfo->dest->next_output_byte = gJpegStagingBuffer;
    cinfo->dest->free_in_buffer = 0x32000;
    return TRUE;
}

// 0x5ebda0
void Func_5ebda0(j_compress_ptr cinfo) {
    int n = cinfo->dest->next_output_byte - gJpegStagingBuffer;
    if (n > 0)
        FileWrite(gJpegFile, gJpegStagingBuffer, n);
}

// 0x5ebdd0
void Func_5ebdd0(RwCamera* camera, jpeg_destination_mgr* dest) {
    struct jpeg_compress_struct cinfo;
    struct jpeg_error_mgr jerr;
    RwImage* image = RsGrabScreen(camera);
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
    unsigned char* pixels = image->cpPixels;
    JSAMPROW row = pixels;
    for (int y = 0; cinfo.next_scanline < cinfo.image_height; y++) {
        row = pixels + image->width * y * 4;
        if (jpeg_write_scanlines(&cinfo, &row, 1) != 1)
            break;
    }
    jpeg_finish_compress(&cinfo);
    jpeg_destroy_compress(&cinfo);
    RwImageDestroy(image);
}

// 0x5ebee0
bool Func_5ebee0(RwRaster* raster, int a1, unsigned int start, unsigned int end) {
    for (unsigned int i = start; i < end; i++) {
        RwRGBA c;
        c.red = gJpegScanline[i * 4];
        c.green = gJpegScanline[i * 4 + 1];
        c.blue = gJpegScanline[i * 4 + 2];
        c.alpha = 0xff;
        *gJpegPixelPtr++ = RwRGBAToPixel(&c, raster->format << 8);
    }
    return true;
}

// 0x5ebf60
bool Func_5ebf60(RwRaster* raster, jpeg_source_mgr* src) {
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
        JSAMPROW row = gJpegScanline;
        if (jpeg_read_scanlines(&cinfo, &row, 1) != 1) {
            ok = false;
            break;
        }
        ok = true;
        for (unsigned int x = 64; x < 576; x++) {
            RwRGBA c;
            c.red = gJpegScanline[x * 4];
            c.green = gJpegScanline[x * 4 + 1];
            c.blue = gJpegScanline[x * 4 + 2];
            c.alpha = 0xff;
            *gJpegPixelPtr++ = RwRGBAToPixel(&c, raster->format << 8);
        }
    }
    jpeg_destroy_decompress(&cinfo);
    return ok;
}

// 0x5ec0c0
void Func_5ec0c0(RwCamera* camera, char** buffer, unsigned int* size) {
    struct jpeg_destination_mgr dest;
    gJpegMemDest = buffer;
    gJpegMemDestSize = *size;
    gJpegMemDestWritten = 0;
    dest.init_destination = Func_5ebbb0;
    dest.empty_output_buffer = Func_5ebbd0;
    dest.term_destination = Func_5ebc30;
    Func_5ebdd0(camera, &dest);
    *size = gJpegMemDestWritten;
}

// 0x5ec120
bool Func_5ec120(RwRaster* raster, char* buffer) {
    struct jpeg_source_mgr src;
    if (!buffer)
        return false;
    gJpegMemSrcOffset = 0;
    memcpy(gJpegStagingBuffer, gMenu.m_pJpegSource, 0x32000);
    src.init_source = Func_5ebb90;
    src.fill_input_buffer = Func_5ebc80;
    src.skip_input_data = Func_5ebcd0;
    src.resync_to_restart = jpeg_resync_to_restart;
    src.term_source = Func_5ebba0;
    src.next_input_byte = gJpegStagingBuffer;
    Func_5ebf60(raster, &src);
    return true;
}

// 0x5ec1a0
void SaveScreenJpeg(RwCamera* camera, const char* path) {
    struct jpeg_destination_mgr dest;
    gJpegFile = FileOpen(path, "wb");
    if ((intptr_t)gJpegFile > 0) { // sic: a signed test of the FILE*
        dest.init_destination = Func_5ebd40;
        dest.empty_output_buffer = Func_5ebd60;
        dest.term_destination = Func_5ebda0;
        Func_5ebdd0(camera, &dest);
        FileClose(gJpegFile);
    }
}
