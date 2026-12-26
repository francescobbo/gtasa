#pragma once
// The pool of quad tree nodes (400 slots of 0x28 bytes, "QuadTreeNodes"); the nodes' operator new / delete use it.
#include "Pool.h"
#include "QuadTreeNode.h"

struct CQuadTreePool : ObjectPool<CQuadTreeNode> {
    __declspec(noinline) CQuadTreePool(int n, const char* name); // 0x5686f0
};

extern CQuadTreePool* gQuadTreePool; // 0xc019b0
