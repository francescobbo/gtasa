#pragma once
#include <stdint.h>
#ifdef MoveMemory
#undef MoveMemory // <windows.h>'s macro (gta-reversed does the same)
#endif
// The game's memory heap (class and field names from gta-reversed Memory/MemoryHeap.h, HeapBlockDesc.h, HeapFreeBlockDesc.h,
// CommonSize.h; each method matched to its gta-reversed namesake by behaviour: the block header is 0x10 bytes, a free block
// adds the free-list links, the heap has a size-sorted free list and 0x40 lists of fixed sizes).
// Three heaps live at 0xd189a8, 0xd189f0 and 0xd18a38 (MemoryMgr.cpp, Win32Platform.cpp).

// the 0x10-byte header before every block of the heap
struct HeapBlockDesc {
    union {
        struct {
            unsigned m_nSize;           // +0x0 (gta-reversed int32; the asm compares it unsigned)
            char m_bInUse;              // +0x4
            char pad_5;
            short m_nMemId;             // +0x6 the heap's id when the block was allocated; -1 on the end block
            int m_pDebugInfo;           // +0x8 an int value, not a pointer (0x7632b0 stores its int argument, 0x7632c0 returns it)
            HeapBlockDesc* m_PrevBlock; // +0xc the block located before this one in memory
        };
        // Reserve four native words so payloads stay 16-byte aligned even when m_PrevBlock widens.
        uintptr_t m_headerWords[4];
    };
    // the block that follows this one when its data is size bytes (native header + size)
    HeapBlockDesc* After(unsigned size) {
        uintptr_t next = (uintptr_t)this + size + sizeof(HeapBlockDesc);
        return (HeapBlockDesc*)next;
    }
    // the data size of this block when next is the block after it (the inverse of After)
    unsigned SizeUntil(HeapBlockDesc* next) {
        return (uintptr_t)next - (uintptr_t)this - sizeof(HeapBlockDesc); // a byte distance
    }
};
typedef char HeapBlockDesc_size_check[sizeof(HeapBlockDesc) == 4 * sizeof(uintptr_t) ? 1 : -1];

// a block that is not in use: its data starts with the links of the free list it is on
struct HeapFreeBlockDesc : HeapBlockDesc {
    HeapFreeBlockDesc* m_Next; // +0x10
    HeapFreeBlockDesc* m_Prev; // +0x14
    void InsertHeapFreeBlock(HeapFreeBlockDesc* desc);        // 0x762ef0 desc right after this
    HeapFreeBlockDesc* FindSmallestFreeBlock(unsigned size);  // 0x762f10 the first of the list that holds size bytes
    void InsertOrderedHeapFreeBlock(HeapFreeBlockDesc* desc); // 0x762f30 into the list sorted by size
    void ReplaceHeapFreeBlock(HeapFreeBlockDesc* desc);       // 0x762f90 desc takes the place of this
};
typedef char HeapFreeBlockDesc_size_check[sizeof(HeapFreeBlockDesc) == 0x18 || sizeof(void*) != 4 ? 1 : -1];

// a list of the free blocks of one fixed size
struct CommonSize {
    HeapFreeBlockDesc m_ListStart; // +0x0
    HeapFreeBlockDesc m_ListEnd;   // +0x18
    int m_BlockSize;               // +0x30
    int m_NumFails;                // +0x34
    int m_NumFreeBlocks;           // +0x38
    void Init(unsigned blockSize);               // 0x762ea0
    void Free(HeapFreeBlockDesc* desc);          // 0x7633c0 desc into the list, counted
};
typedef char CommonSize_size_check[sizeof(CommonSize) == 0x3c || sizeof(void*) != 4 ? 1 : -1];

class CMemoryHeap {
public:
    CMemoryHeap();                                                                           // 0x762fc0 clears the start
    void Init(void* mem, unsigned size, int bInitSizes);                                     // 0x763960
    void* Malloc(unsigned size);                                                             // 0x763530
    void Free(void* p);                                                                      // 0x763610
    void* Realloc(void* p, unsigned size);                                                   // 0x763700
    void FillInBlockData(HeapFreeBlockDesc* desc, HeapBlockDesc* nextDesc, unsigned size);   // 0x763400
    void RegisterMalloc(HeapFreeBlockDesc* desc);                                            // 0x763270
    void RegisterFree(HeapFreeBlockDesc* desc);                                              // 0x763290
    void IntegrityCheck();                                                                   // 0x763040
    void ParseHeap();                                                                        // 0x763160 writes heap.txt
    void* MoveHeapBlock(HeapFreeBlockDesc* free, HeapFreeBlockDesc* used);                   // 0x7637e0
    HeapFreeBlockDesc* WhereShouldMemoryMove(void* p);                                                    // 0x7632e0 a free block that p's block could move into
    void* MoveMemory(void* p);                                                               // 0x763860 (thiscall: this in ecx, passed on)
    void* Func_763890(void* p, void** pOld, unsigned align);                             // 0x763890 (gta-reversed's second MoveMemory overload; distinct name for tools)
    HeapBlockDesc* m_FirstBlock;       // +0x0
    HeapBlockDesc* m_LastBlock;        // +0x4 the end block (size 0, in use)
    HeapFreeBlockDesc m_FreeListBegin; // +0x8 the size-sorted free list: begin and end sentinels
    HeapFreeBlockDesc m_FreeListEnd;   // +0x20
    CommonSize* m_paCommonSizes;       // +0x38 0x40 lists of the sizes 0x10..0x400 (0 without)
    char m_bMovingRestricted;          // +0x3c
    char pad_3d[3];
    unsigned m_nMemUsed;               // +0x40
    int m_nMemId;                      // +0x44
};
typedef char CMemoryHeap_size_check[sizeof(CMemoryHeap) == 0x48 || sizeof(void*) != 4 ? 1 : -1];
