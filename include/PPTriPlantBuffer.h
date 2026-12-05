#pragma once
#include "Vector.h"

// Name and layout: gta-reversed CPPTriPlantBuffer / PPTriPlant (game_sa/PPTriPlantBuffer.h), correlated by
// behaviour with 0x5f6d70 (flush: draws the batched plants with the texture set's model table) and by the
// field offsets that the draw routine 0x5f68d0 reads (+0x24 centre, +0x30 model, +0x32 count, ...).
struct CPPTriPlant {
    CVector v1;                  // +0x0
    CVector v2;                  // +0xc
    CVector v3;                  // +0x18
    CVector centre;              // +0x24
    unsigned short model;        // +0x30
    unsigned short count;        // +0x32
    float scale_xy;              // +0x34
    float scale_z;               // +0x38
    void* texture;               // +0x3c
    unsigned char colour[4];     // +0x40 (r, g, b, alpha)
    unsigned char intensity;     // +0x44
    unsigned char intensity_var; // +0x45
    char pad_46[0x2];
    float seed;            // +0x48
    float scale_var_xy;    // +0x4c
    float scale_var_z;     // +0x50
    float wind_bend_scale; // +0x54
    float wind_bend_var;   // +0x58
};
typedef char CPPTriPlant_size_check[sizeof(CPPTriPlant) == 0x5c || sizeof(void*) != 4 ? 1 : -1];

// The plant batch at 0xc8fd38.
class CPPTriPlantBuffer {
public:
    int m_CurrentIndex;          // +0x0
    CPPTriPlant m_Buffer[32];    // +0x4
    int m_PlantModelsSet;        // +0xb84
    void** m_pPlantModelsTab[4]; // +0xb88

    void SetType(int set);                          // 0x5f6670
    int GetType();                                  // 0x5f6680
    bool SetPlantModelsTab(int set, void** tab);    // 0x5f6840
    void** GetPlantModelsTab(int set);              // 0x5f6870
    void Flush();                                   // 0x5f6d70
    CPPTriPlant* GetPPTriPlantPtr(int amountToAdd); // 0x5f6df0
    void ChangeCurrentPlantModelsSet(int set);      // 0x5f6e20
    void IncreaseBufferIndex(int set, int amount);  // 0x5f6e50
};
typedef char CPPTriPlantBuffer_size_check[sizeof(CPPTriPlantBuffer) == 0xb98 || sizeof(void*) != 4 ? 1 : -1];
