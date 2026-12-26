#pragma once
// Placeholder name: XORs read data with a 16-byte key (global at 0xbf0958).
class CStreamXorTransform {
public:
    // 0x4e6bb0 target: ??0CStreamXorTransform@@QAE@XZ
    CStreamXorTransform() { InitKey(); }
    // 0x4e6bc0 target: ??1CStreamXorTransform@@QAE@XZ
    ~CStreamXorTransform() {}
    void InitKey();                                     // 0x4fec30 (StreamXorTransform.cpp)
    void Apply(void* buf, unsigned size, unsigned pos); // 0x4fec80 (StreamXorTransform.cpp)
    unsigned char m_key[16];
};
