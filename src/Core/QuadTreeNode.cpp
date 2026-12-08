// Boundary: unproven: objmap low confidence; CQuadTreeNode scalar deleting dtor (0x4045c0), split by class.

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

// the original's scalar deleting dtor (??_G): ~CQuadTreeNode, then operator delete when flags & 1; nothing in this unit deletes a node, so written out
// 0x4045c0
CQuadTreeNode* CQuadTreeNode::DestroyNode_4045c0(unsigned char flags) {
    this->~CQuadTreeNode();
    if (flags & 1)
        operator delete(this);
    return this;
}
