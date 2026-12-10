// Boundary: unproven: objmap low confidence (0x404190-0x4045f0 floating); CEntity accessors, split by class.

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

// 0x4043f0
int CEntity::GetStatus() { return m_status; }

// 0x404410
void CEntity::SetIplIndex(char a0) { m_IplIndex = a0; }

// 0x404430
int CEntity::GetModelIndex() { return m_modelIndex; }

// 0x404450
void CEntity::SetLod(CEntity* a0) { m_lod = a0; }

// 0x404400
char CEntity::GetAreaCode() { return m_areaCode; }

// 0x404420
char CEntity::GetIplIndex() { return m_IplIndex; }

// 0x404440
CEntity* CEntity::GetLod() { return m_lod; }
