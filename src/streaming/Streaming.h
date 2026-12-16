#pragma once
// Declarations of Streaming.cpp's free functions that other units call.

void RequestFile(int id, unsigned pos, int size, int img, int flags); // 0x40a520
void LoadAllRequestedModels(bool onlyPriority);               // 0x40fc00 loads everything requested (or only the priority requests)

// Defined in Streaming.cpp
int RandomRange(int lo, int hi); // 0x407320
int GetLoadedCopPed(); // 0x407ea0 (model of a cop for the current zone)
void RequestModel(int id, int flags); // 0x408b00
void StreamingRemoveModel(int model); // 0x408cd0
void SetModelIsDeletable(int id); // 0x40a060
void SetModelTxdIsDeletable(int id); // 0x40a0c0
void ClearModelFlag4(int id); // 0x40a130
void StreamingLoadScene(float* pos); // 0x40fd60
extern unsigned short MI_HARVESTERBODYPART1; // 0x93ff6c
extern bool gStreamHarvesterModelsThisFrame; // 0x95c4ce
