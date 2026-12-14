// 0x4d9540-0x4d9e60: CAnimBlendHierarchy (an animation: its sequences, total time, (un)compression into one
// frame block). Its own object: RemoveAnimSequences (0x4d9db0) calls CAnimManager::RemoveFromUncompressedCache
// (0x4de4a0, 72 bytes), which the Animation/AnimBlendAggregate.cpp aggregate inlined; every call out of the range is kept (into
// CAnimBlendSequence 0x4db1c0-0x4db910, CAnimManager 0x4de380/0x4de4a0, RwMalloc/RwFree/RwMemoryMove, the hash
// 0x54d090), and so is every call in (CAnimManager 0x4de060-0x4dea80).
// Order: CAnimBlendClumpData before, CAnimBlendNode after (alphabetical, like CAnimBlendAssociation before them).
// Start: the CAnimBlendSequence frame getters (0x4d9540, 0x4d9570) and the 1/60 time helper (0x4d95a0) have no
// caller and are inlined by CalcTotalTime / CalcTotalTimeCompressed; likewise the sequence-0 frame block
// (0x4d9a00, inlined in 0x4d9a90/0x4d9b70/0x4d9c10/0x4d9db0) and ??_ECAnimBlendSequence (0x4d9a30) sit just
// before their first user. End: 0x4d9e60-0x4da020 (CInterpFrame helpers, quaternion encoders, no callers) are
// inlined by CAnimBlendSequence and CAnimBlendNode, not here. Unit name inferred.
#include "AnimBlendHierarchy.h"
#include "AnimBlendSequence.h"
#include "AnimManager.h"
#include "KeyFrame.h"
#include "KeyFrameCompressed.h"
#include "KeyFrameTransCompressed.h"
#include "rw_api.h"

unsigned HashKeyUpper(const char* s); // 0x54d090
void* RwMemoryMove(void* a0);         // 0x778760

// 0x4d9540
void* CAnimBlendSequence::GetUncompressedFrame_4d9540(int i) {
    bool trans = (flags >> 1) & 1;
    if (trans)
        return frames + i * 0x20;
    return frames + i * 5 * 4;
}

// 0x4d9570
void* CAnimBlendSequence::GetCompressedFrame_4d9570(int i) {
    bool trans = (flags >> 1) & 1;
    if (trans)
        return frames + i * 0x10;
    return frames + i * 5 * 2;
}

// 0x4d95a0
float Func_4d95a0(short a0) { return a0 * 0.01666666753590107; }

// 0x4d95c0
CAnimBlendHierarchy::CAnimBlendHierarchy() {
    seqs = 0;
    numSeqs = 0;
    compressed = 0;
    field_b = 0;
    block = -1;
    totalTime = 0.0f;
    field_14 = 0;
}

// 0x4d95e0
CAnimBlendSequence* CAnimBlendHierarchy::FindSequenceByName(const char* name) {
    unsigned key = HashKeyUpper(name);
    for (int i = 0; i < numSeqs; i++) {
        if (seqs[i].hash == key)
            return &seqs[i];
    }
    return 0;
}

// 0x4d9630
void CAnimBlendHierarchy::SetName(const char* n) { hash = HashKeyUpper(n); }

// total time = the longest sequence; frame times become deltas
// 0x4d9650
void CAnimBlendHierarchy::CalcTotalTime() {
    totalTime = 0.0f;
    for (int i = 0; i < numSeqs; i++) {
        CAnimBlendSequence* seq = &seqs[i];
        float t = ((KeyFrame*)seq->GetUncompressedFrame_4d9540(seq->numFrames - 1))->deltaTime;
        if (totalTime < t)
            totalTime = t;
        for (int j = seq->numFrames - 1; j > 0; j--) {
            KeyFrame* kf = (KeyFrame*)seq->GetUncompressedFrame_4d9540(j);
            KeyFrame* prev = (KeyFrame*)seq->GetUncompressedFrame_4d9540(j - 1);
            kf->deltaTime -= prev->deltaTime;
        }
    }
}

// total time from compressed frames; frame times become deltas
// 0x4d9880
void CAnimBlendHierarchy::CalcTotalTimeCompressed() {
    totalTime = 0.0f;
    for (int s = 0; s < numSeqs; s++) {
        CAnimBlendSequence& q = seqs[s];
        // the frame records: 0x10 bytes with translation (KeyFrameTransCompressed), else 10 bytes; time at +8 in both
        if (q.flags >> 1 & 1) {
            KeyFrameTransCompressed* f = (KeyFrameTransCompressed*)q.frames;
            float t = f[q.numFrames - 1].deltaTime * 0.01666666753590107;
            if (totalTime < t)
                totalTime = t;
            for (int i = q.numFrames - 1; i > 0; i--)
                f[i].deltaTime -= f[i - 1].deltaTime;
        } else {
            KeyFrameCompressed* f = (KeyFrameCompressed*)q.frames;
            float t = f[q.numFrames - 1].deltaTime * 0.01666666753590107;
            if (totalTime < t)
                totalTime = t;
            for (int i = q.numFrames - 1; i > 0; i--)
                f[i].deltaTime -= f[i - 1].deltaTime;
        }
    }
}

// 0x4d9980
void CAnimBlendHierarchy::RemoveQuaternionFlips() {
    for (int i = 0; i < numSeqs; i++)
        seqs[i].RemoveQuaternionFlips();
}

// one block for all sequences' frames
// 0x4d99b0
char* CAnimBlendHierarchy::AllocSequenceBlock(bool compressed) {
    int n = 0;
    for (int i = 0; i < numSeqs; i++)
        n += seqs[i].GetDataSize(compressed);
    return (char*)RwMalloc(n, 0);
}

// the compiler's vector deleting destructor, emitted for the `delete[] seqs` in CAnimBlendHierarchy::RemoveAnimSequences
// the frame block the sequences share (0 when each owns its frames); no caller, inlined by its users below
// 0x4d9a00
void* CAnimBlendHierarchy::GetSequenceBlock_4d9a00() {
    CAnimBlendSequence* s = seqs;
    bool shared = (s->flags >> 3) & 1;
    if (shared) {
        bool packed = (s->flags >> 2) & 1;
        if (packed)
            return s->GetCompressedFrame_4d9570(0);
        return s->GetUncompressedFrame_4d9540(0);
    }
    return 0;
}

// 0x4d9a30 target: ??_ECAnimBlendSequence@@QAEPAXI@Z

// 0x4d9a90
void CAnimBlendHierarchy::Uncompress() {
    char* b = AllocSequenceBlock(false);
    char* old = (seqs[0].flags >> 3 & 1) ? seqs[0].frames : 0;
    for (int i = 0; i < numSeqs; i++) {
        seqs[i].Uncompress(b);
        b += seqs[i].GetDataSize(false);
    }
    if (old)
        RwFree(old);
    compressed = 0;
    if (totalTime == 0.0f) {
        for (int i = 0; i < numSeqs; i++)
            seqs[i].RemoveQuaternionFlips();
        CalcTotalTime();
    }
}

// 0x4d9b70
void CAnimBlendHierarchy::Compress_4d9b70() {
    char* data = AllocSequenceBlock(true);
    void* oldBlock = GetSequenceBlock_4d9a00();
    for (int i = 0; i < numSeqs; i++) {
        seqs[i].Compress(data);
        data += seqs[i].GetDataSize(true);
    }
    if (oldBlock)
        RwFree(oldBlock);
}

// 0x4d9c10
void CAnimBlendHierarchy::RemoveUncompressedData() {
    char* b = AllocSequenceBlock(true);
    char* old = (char*)GetSequenceBlock_4d9a00();
    for (int i = 0; i < numSeqs; i++) {
        seqs[i].CompressIfAny(b);
        b += seqs[i].GetDataSize(true);
    }
    if (old)
        RwFree(old);
    compressed = 1;
}

// 0x4d9cc0
bool CAnimBlendHierarchy::MoveMemory_4d9cc0() {
    if (!seqs)
        return false;
    bool moved = false;
    if (!(seqs->flags & 8)) {
        for (int i = 0; i < numSeqs; i++) {
            if (seqs[i].MoveMemory_4db7a0())
                moved = true;
        }
    } else {
        char* oldPtr = seqs->frames;
        if (oldPtr) {
            char* newPtr = (char*)RwMemoryMove(oldPtr);
            if (newPtr != oldPtr) {
                int delta = (int)(newPtr - oldPtr);
                for (int i = 0; i < numSeqs; i++)
                    seqs[i].frames += delta;
                return true;
            }
        }
    }
    return moved;
}

// 0x4d9d70
void CAnimBlendHierarchy::Func_4d9d70() {
    CAnimManager::UncompressAnimation(this);
    for (int i = 0; i < numSeqs; i++)
        seqs[i].Func_4db7d0();
}

// ~sequences: out of the cache, the sequences freed (and the block of their frames when they share
// one, flag 8)
// 0x4d9db0
void CAnimBlendHierarchy::RemoveAnimSequences() {
    void* frameBlock = 0;
    if (seqs)
        frameBlock = GetSequenceBlock_4d9a00();
    CAnimManager::RemoveFromUncompressedCache(this);
    if (seqs)
        delete[] seqs;
    totalTime = 0.0f;
    seqs = 0;
    numSeqs = 0;
    if (frameBlock)
        RwFree(frameBlock);
}

// 0x4d9e40
CAnimBlendHierarchy::~CAnimBlendHierarchy() { RemoveAnimSequences(); }

// name: Android CAnimBlendHierarchy::Shutdown
// 0x4d9e50
void CAnimBlendHierarchy::Shutdown() {
    RemoveAnimSequences();
    compressed = 0;
}
