#pragma once
// Declarations of unit_40ff50.cpp's functions that other units call (collision helpers).
class CMatrix;
class CColModel;
class CColPoint;
struct CStoredCollPoly;

int ProcessColModels_417140(CMatrix* mA, CColModel* cmA, CMatrix* mB, CColModel* cmB, CColPoint* points, CColPoint* linePoints,
                            float* lineDists, bool split); // 0x417140
// the line against a col model in matrix m; stored (when set): the triangle hit, in world space
bool ProcessLineOfSightColModel(const float* line, const CMatrix* m, const CColModel* cm, CColPoint* cp, float* minT, char seeThrough,
                                char unused, CStoredCollPoly* stored); // 0x4162c0
