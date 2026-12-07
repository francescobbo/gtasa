#pragma once
// Declarations of unit_43c620.cpp's functions that other units call.
struct CVector;
class CPed;

void PathPositionAndSpeed(const CVector* a, const CVector* b, const CVector* da, const CVector* db, float t, int time,
                          CVector* pos, CVector* speed); // 0x43f0b0
bool IsConversationAtNode(char* nodeName, CPed* ped); // 0x43d630 (upper-cases nodeName in place)
