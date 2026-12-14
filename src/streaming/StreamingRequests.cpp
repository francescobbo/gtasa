// Boundary: unproven: objmap low confidence (0x404190-0x4045f0 floating); model/IPL request helpers (streaming ids; 0x62a7 = IPL base).

#include "Entity.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "Rect.h"
#include "Vector2D.h"
#include "StreamingInfo_407.h"
#include "QuadTreeNode.h"

void RequestModel_408b00(int id, int flags);         // 0x408b00
void StreamingRemoveModel(int id);                     // 0x408cd0

// 0x4044d0
bool IsModelLoaded_4044d0(int id) { return gStreamingInfo[id].loadState == 1; }

// 0x4044f0
int GetModelFlags_4044f0(int id) { return gStreamingInfo[id].flags; }

// streaming ids 0x62a7.. are the IPL files
// 0x404510
void RequestIpl_404510(int i, int flags) { RequestModel_408b00(i + 0x62a7, flags); }

// 0x404530
void RemoveIpl_404530(int i) { StreamingRemoveModel(i + 0x62a7); }

// 0x404550
int GetIplFlags_404550(int i) { return gStreamingInfo[i + 0x62a7].flags; }
