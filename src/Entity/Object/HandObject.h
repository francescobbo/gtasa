#pragma once
#include "Object.h"
class CPed;

class CHandObject : public CObject { // vtable 0x8b1d5c
public:
    CHandObject(int model, CPed* ped, char left); // 0x5b5d60
    ~CHandObject() {}
    void ProcessControl();
    void PreRender();
    void Render();

    CPed* m_ped;       // +0x17c
    int m_boneIndex;   // +0x180 index in the ped's HAnim matrix array
    void* m_texture;   // +0x184 ped texture used by the hand material
    bool m_firstFrame; // +0x188 skip hiding the ped's own hand on the first pre-render
};
typedef char CHandObject_size_check[sizeof(CHandObject) == 0x18c || sizeof(void*) != 4 ? 1 : -1];
