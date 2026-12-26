#pragma once
// CRGBA: shared class of the units' copies CRGBA_46d, CRGBA_4f5, CRGBA_521, CRGBA_54e, CRGBA_5eb, CRGBA_5f9, CRGBA_74d and the unit-0x72f340 view (tools/promote.py).
// The constructor 0x72f340 (4 bytes: r, g, b, a; ret 0x10 in the exe's calling shape, returns this) is the one the exe calls
// for colour temporaries and globals; a default-constructed colour is left uninitialised (no code), as the callers that
// fill a pixel (Plugins/JPegCompressPlugin/JPegFrontEnd.cpp: JPEG decoder fills a pixel, a = 0xff) need.
class CRGBA {
public:
    CRGBA() {}
    CRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a); // 0x72f340 (name from the exe's use: it sets the four bytes)
    CRGBA& CopyChannels(const CRGBA& other); // 0x468210 copies the four bytes one by one (name ours)
    unsigned char r, g, b, a; // +0x0 .. +0x3
};
typedef char CRGBA_size_check[sizeof(CRGBA) == 4 || sizeof(void*) != 4 ? 1 : -1];
