#pragma once
// Fixed-size object pool (names ours). Out-of-line instances for the task pool (0x80-byte slots)
// are in the CTask unit (0x639af0-0x639be0); Delete is also inlined into the CEvent scalar
// deleting dtors (0x4c0bb0). Each slot has a flag byte: bit 7 = free, bits 0-6 a counter bumped
// on every allocation (New updates it with the xor/and-0x7f bitfield sequence, 0x639bb7).
struct PoolFlags {
    unsigned char id : 7;
    unsigned char free : 1;
};

// Flag accessors as free inline templates, not members: an explicit instantiation would emit
// members out of line, and the task pool's object has no such copies (0x639ae0-0x639be0).
template <class P> inline bool PoolIsFree(P* p, int i) { return p->flags[i].free; }
template <class P> inline int PoolGetId(P* p, int i) { return p->flags[i].id; }
template <class P> inline void PoolSetFree(P* p, int i, char v) {
    if (v) {
        p->flags[i].free = 1;
        return;
    }
    p->flags[i].free = 0;
}
template <class P> inline void PoolSetId(P* p, int i, char id) { p->flags[i].id = id; }

template <class T> struct ObjectPool {
    T*         objects;   // +0x0
    PoolFlags* flags;     // +0x4, one per slot
    int        size;      // +0x8
    int        firstFree; // +0xc, search start for New, lowered by Delete
    bool       ownsArrays; // +0x10, objects/flags were allocated by the pool (Flush frees them)

    // 0x441960 (as a placeholder) and ~45 byte-identical instances, one per pool type: unreferenced,
    // kept by the linker (no /OPT:REF). Bytes equal a ~ObjectPool() { Flush(); } instance too.
    void Flush() {
        if (size > 0) {
            if (ownsArrays) {
                operator delete[](objects);
                operator delete[](flags);
            }
            objects = 0;
            flags = 0;
            size = 0;
            firstFree = 0;
            return;
        }
    }

    // 0x639ae0 (task pool)
    int GetSize() { return size; }
    // 0x639af0 (task pool)
    T* GetAt(int i) { return flags[i].free ? 0 : &objects[i]; }
    // 0x639b10 (task pool)
    int GetId(int i) { return flags[i].id; }
    // 0x639b80 (task pool), 0x405aa0 (IPL pool): next free slot after firstFree, wrapping once.
    // Goes through the flag helpers below: their inlined copies give the original's register
    // moves and memory-operand id increment (direct bitfield access: 64%; 0x403fd0 likewise).
    T* New() {
        bool wrapped = false;
        do {
            if (++firstFree == size) {
                firstFree = 0;
                if (wrapped) return 0;
                wrapped = true;
            }
        } while (!PoolIsFree(this, firstFree));
        PoolSetFree(this, firstFree, false);
        PoolSetId(this, firstFree, PoolGetId(this, firstFree) + 1);
        return &objects[firstFree];
    }
    bool IsValidPointer(T* object) {
        // The pointer may come from outside this pool. Compare 32-bit addresses first.
        int offset = (int)((unsigned)object - (unsigned)objects);
        int index = offset / (int)sizeof(T);
        if (index < 0 || index >= size)
            return false;
        return !flags[index].free;
    }

    // 0x639be0 (task pool)
    void Delete(T* p) {
        int i = p - objects;
        flags[i].free = 1;
        if (i < firstFree) firstFree = i;
    }
};
