#pragma once
// CAnimBlendSequence: one animation sequence (bone), 0xc bytes (records of CAnimBlendHierarchy::seqs). Name from
// gta-reversed (CAnimBlendSequence; layout agrees: +0 name hash / bone tag, +4 flag bits, +6 frame count, +8 frames).
// Was CAnimSeq (include/AnimSeq.h). Moved from unit_4d9422.cpp, which defines its methods.
// Sequence: hash / bone tag +0, flags +4 (1 rotation, 2 translation, 4 compressed, 8 data not owned, 0x10 bone tag),
// frame count +6, frames +8 (0x14 / 0x20 floats: quat, time +0x10, translation; compressed 10 / 0x10 bytes of shorts).
class CAnimBlendSequence {
public:
    __declspec(noinline) void SetName(const char* n);                                       // 0x4db2a0
    __declspec(noinline) void SetBoneTag(int tag);                                          // 0x4db2c0
    __declspec(noinline) void SetNumFrames(int n, bool trans, bool compressed, void* data); // 0x4db330
    __declspec(noinline) void RemoveQuaternionFlips();                                      // 0x4db7e0
    CAnimBlendSequence();                                                                   // 0x4db260
    __declspec(noinline) ~CAnimBlendSequence();                                             // 0x4db280
    __declspec(noinline) int GetDataSize(bool compressed);                                  // 0x4db2e0
    void Uncompress(char* data);
    void Compress(char* data);
    __declspec(noinline) void CompressIfAny(char* data);
    void* GetUncompressedFrame_4d9540(int i);
    void* GetCompressedFrame_4d9570(int i);
    void* DeletingDtor_4d9a30(unsigned char flags);
    __declspec(noinline) bool MoveMemory_4db7a0();
    // empty thiscall, body defined in its own unit (declared without body so the loop keeps the call)
    __declspec(noinline) void Func_4db7d0();       // 0x4db7d0
    char Func_4d8a20(int a0);                      // 0x4d8a20 flags & a0 != 0 (no caller)
    unsigned short Func_4db1c0(unsigned short a0); // 0x4db1c0
    void Func_4db1d0(unsigned short a0);           // 0x4db1d0
    unsigned hash;
    unsigned short flags;
    short numFrames;
    char* frames;
};
typedef char CAnimBlendSequence_size_check[sizeof(CAnimBlendSequence) == 0xc || sizeof(void*) != 4 ? 1 : -1];
