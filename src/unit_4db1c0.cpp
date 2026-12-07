// 0x4db1c0-0x4db910: CAnimBlendSequence (sequence frames: flags, names, (de)compression). Its own object:
// 0x4d9d70 calls the empty 0x4db7d0 in a loop (a caller that saw the body would drop the calls), and every
// other member here is called, never inlined, from AnimBlendHierarchy.cpp (0x4d9540-0x4d9e60) and 0x4dedcd-0x4df5b3;
// nothing here calls back into either. Start: after the CAnimBlendNode functions (to 0x4dae90+); end: 0x4db910 starts
// CInterpFrame. Unit name inferred.
#include "VisibilityPlugins.h"
#include "StaticObjects.h"
#include "AudioEngine.h"
#include "Pad.h"
#include "AnimBlendAssoc.h"
#include "PlayerPed.h"
#include "Directory.h"
#include "Quaternion.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "PlacementNew.h"
#include "Vector.h"
#include "BaseModelInfo.h"
#include "AnimBlock.h"
#include "AnimBlendAssocGroup.h"
#include "AnimBlendAssocGroupArray.h"
#include "AnimBlendHierarchy.h"
#include "AnimBlendSequence.h"
#include "unit_763a90.h"
#include "unit_4d9422.h"
#include "KeyFrame.h"
#include "KeyFrameTrans.h"
#include "KeyFrameCompressed.h"
#include "KeyFrameTransCompressed.h"
#include "AnimSequenceChunk.h"
#include "AnimFileChunkHeader.h"
#include "AnimManager.h"
#include "AnimBlendClumpData.h"
#include "AnimBlendNode.h"
#include "RpAtomic.h"
#include "RpHAnimHierarchy.h"
#include "AnimStaticAssoc.h"
#include "LinkList.h"
#include "DataGlobalsC.h"
#include "KeyboardState.h"
#include "MouseState.h"
#include "Common.h"
#include "AnimAssocDefinition.h"
#include "InterpFrame.h"
#include "RtAnimInterpolatorInfo.h"
#include "RtAnimAnimation.h"
#include "RdataConsts.h"
#include "RootSums.h"
#include "Weapon.h"
#include "rw_api.h"
#include "StreamingInfo_407.h"
#include "AnimManagerData.inc" // gAnimAssocDefinitions (0x91a640) and its tables (0x917830-0x91a640)
unsigned HashKeyUpper(const char* s);        // 0x54d090
void* RwMemoryMove(void* a0);                   // 0x778760

// 0x4db1c0
unsigned short CAnimBlendSequence::Func_4db1c0(unsigned short a0) {
    flags |= a0;
    return a0;
}

// 0x4db1d0
void CAnimBlendSequence::Func_4db1d0(unsigned short a0) { flags &= ~a0; }

// 0x4db1e0
short EncodeAnimFrameTime(float time) { return (short)(time * 60.0 + 0.5); }

// 0x4db200
short EncodeAnimTranslation(float component) { return (short)(component * 1024.0); }

// 0x4db220
void EncodeAnimTranslationVector(short* out, const CVector* translation) {
    out[0] = (short)(translation->x * 1024.0);
    out[1] = (short)(translation->y * 1024.0);
    out[2] = (short)(translation->z * 1024.0);
}

// 0x4db260
// target: ??0CAnimBlendSequence@@QAE@XZ
CAnimBlendSequence::CAnimBlendSequence() {
    flags = 0;
    numFrames = 0;
    frames = 0;
    *(short*)&hash = -1;
}

// 0x4db280
// target: ??1CAnimBlendSequence@@QAE@XZ
CAnimBlendSequence::~CAnimBlendSequence() {
    if (!(flags & 8) && frames)
        RwFree(frames);
}

// 0x4db2a0
void CAnimBlendSequence::SetName(const char* n) { hash = HashKeyUpper(n); }

// 0x4db2c0
void CAnimBlendSequence::SetBoneTag(int tag) {
    if (tag != -1) {
        flags |= 16;
        *(short*)&hash = tag; // sic: the tag is the 16-bit view of +0 (as in the ctor)
    }
}

// ---- anim (de)compression (exe bring-up)
// frame data size of the sequence, compressed or not
// 0x4db2e0
int CAnimBlendSequence::GetDataSize(bool compressed) {
    if (compressed)
        return (bool)((flags >> 1) & 1) ? numFrames << 4 : numFrames * 10;
    return (bool)((flags >> 1) & 1) ? numFrames << 5 : numFrames * 0x14;
}

// frame storage: given data (from the file block) or allocated
// 0x4db330
void CAnimBlendSequence::SetNumFrames(int n, bool trans, bool compressed, void* data) {
    if (trans) {
        flags |= 3;
        if (!data)
            data = RwMalloc(compressed ? n * sizeof(KeyFrameTransCompressed) : n * sizeof(KeyFrameTrans), 0);
    } else {
        flags |= 1;
        if (!data)
            data = RwMalloc(compressed ? n * sizeof(KeyFrameCompressed) : n * sizeof(KeyFrame), 0);
    }
    frames = (char*)data;
    numFrames = (short)n;
    if (compressed)
        flags |= 4;
}

// 0x4db3b0
void CAnimBlendSequence::Uncompress(char* data) {
    if (!numFrames)
        return;
    char* d = data;
    if (!(flags >> 1 & 1)) {
        if (!d)
            d = (char*)RwMalloc(numFrames * sizeof(KeyFrame), 0);
        for (int i = 0; i < numFrames; i++) {
            KeyFrameCompressed* s = ((KeyFrameCompressed*)frames) + i;
            KeyFrame* o = ((KeyFrame*)d) + i;
            o->rot.x = s->rot[0] * 0.000244140625f;
            o->rot.y = s->rot[1] * 0.000244140625f;
            o->rot.z = s->rot[2] * 0.000244140625f;
            o->rot.w = s->rot[3] * 0.000244140625f;
            o->deltaTime = s->deltaTime * 0.016666668f;
        }
    } else {
        if (!d)
            d = (char*)RwMalloc(numFrames * sizeof(KeyFrameTrans), 0);
        for (int i = 0; i < numFrames; i++) {
            KeyFrameTransCompressed* s = ((KeyFrameTransCompressed*)frames) + i;
            KeyFrameTrans* o = ((KeyFrameTrans*)d) + i;
            o->rot.x = s->rot[0] * 0.000244140625f;
            o->rot.y = s->rot[1] * 0.000244140625f;
            o->rot.z = s->rot[2] * 0.000244140625f;
            o->rot.w = s->rot[3] * 0.000244140625f;
            o->deltaTime = s->deltaTime * 0.016666668f;
            o->trans.x = s->trans[0] * 0.0009765625f;
            o->trans.y = s->trans[1] * 0.0009765625f;
            o->trans.z = s->trans[2] * 0.0009765625f;
        }
    }
    if (!(flags >> 3 & 1))
        RwFree(frames);
    frames = d;
    if (data)
        flags = (flags | 8) & 0xfffb;
    else
        flags &= 0xfff3;
}

// 0x4db5a0
void CAnimBlendSequence::Compress(char* data) {
    if (!numFrames)
        return;
    char* d = data;
    unsigned char fb = (unsigned char)flags;
    if ((bool)(fb >> 1 & 1)) {
        if (!d)
            d = (char*)RwMalloc(numFrames * sizeof(KeyFrameTransCompressed), 0);
        KeyFrameTrans* s = (KeyFrameTrans*)frames;
        KeyFrameTransCompressed* o = (KeyFrameTransCompressed*)d;
        for (int i = 0; i < numFrames; i++) {
            o->rot[0] = (short)(int)(s->rot.x * 4096.0);
            o->rot[1] = (short)(int)(s->rot.y * 4096.0);
            o->rot[2] = (short)(int)(s->rot.z * 4096.0);
            o->rot[3] = (short)(int)(s->rot.w * 4096.0);
            o->deltaTime = (short)(int)(s->deltaTime * 60.0 + 0.5);
            o->trans[0] = (short)(int)(s->trans.x * 1024.0);
            o->trans[1] = (short)(int)(s->trans.y * 1024.0);
            o->trans[2] = (short)(int)(s->trans.z * 1024.0);
            s++;
            o++;
        }
    } else {
        if (!d)
            d = (char*)RwMalloc(numFrames * sizeof(KeyFrameCompressed), 0);
        KeyFrame* s = (KeyFrame*)frames;
        KeyFrameCompressed* o = (KeyFrameCompressed*)d;
        for (int i = 0; i < numFrames; i++) {
            o->rot[0] = (short)(int)(s->rot.x * 4096.0);
            o->rot[1] = (short)(int)(s->rot.y * 4096.0);
            o->rot[2] = (short)(int)(s->rot.z * 4096.0);
            o->rot[3] = (short)(int)(s->rot.w * 4096.0);
            o->deltaTime = (short)(int)(s->deltaTime * 60.0 + 0.5);
            s++;
            o++;
        }
    }
    if (!(flags >> 3 & 1))
        RwFree(frames);
    frames = d;
    if (data)
        flags |= 0xc;
    else
        flags = (flags & 0xfff7) | 4;
}

// 0x4db7a0
bool CAnimBlendSequence::MoveMemory_4db7a0() {
    if ((flags >> 3 & 1) || !frames)
        return false;
    char* newPtr = (char*)RwMemoryMove(frames);
    if (newPtr == frames)
        return false;
    frames = newPtr;
    return true;
}

// empty (called in a loop by 0x4d9d70)
// 0x4db7d0
void CAnimBlendSequence::Func_4db7d0() {}

// each quaternion on the same side as the previous one
// 0x4db7e0
void CAnimBlendSequence::RemoveQuaternionFlips() {
    if (numFrames < 2)
        return;
    int stride = (flags >> 1 & 1) ? 0x20 : 0x14;
    CQuaternion* p = &((KeyFrame*)frames)->rot;
    float a = p->x, b = p->y, c = p->z, d = p->w;
    for (int i = 1; i < numFrames; i++) {
        char* pq = frames + i * stride;
        CQuaternion* q = &((KeyFrame*)pq)->rot;
        if (b * q->y + q->x * a + c * q->z + d * q->w < 0.0f) {
            q->x = -q->x;
            q->y = -q->y;
            q->z = -q->z;
            q->w = -q->w;
        }
        a = q->x;
        b = q->y;
        c = q->z;
        d = q->w;
    }
}

// 0x4db8e0
void CAnimBlendSequence::CompressIfAny(char* data) {
    if (numFrames)
        Compress(data);
}
