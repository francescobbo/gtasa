#pragma once
// Fixed-size object pool (names ours). Out-of-line instances for the task pool (0x80-byte slots)
// are in the CTask unit (0x639af0-0x639be0); Delete is also inlined into the CEvent scalar
// deleting dtors (0x4c0bb0). Each slot has a flag byte: bit 7 = free, bits 0-6 a counter bumped
// on every allocation (New updates it with the xor/and-0x7f bitfield sequence, 0x639bb7).
struct PoolFlags {
    unsigned char id : 7;
    unsigned char free : 1;
};

template <class T> struct ObjectPool {
    T*         objects;   // +0x0
    PoolFlags* flags;     // +0x4, one per slot
    int        size;      // +0x8
    int        firstFree; // +0xc, search start for New, lowered by Delete

    // 0x639ae0 (task pool)
    int GetSize() { return size; }
    // 0x639af0 (task pool)
    T* GetAt(int i) { return flags[i].free ? 0 : &objects[i]; }
    // 0x639b10 (task pool)
    int GetId(int i) { return flags[i].id; }
    // 0x639b80 (task pool): next free slot after firstFree, wrapping once. Not matched yet (64%,
    // register choice in the flag update; see build/lowhang/skipped.tsv).
    T* New() {
        bool wrapped = false;
        do {
            if (++firstFree == size) {
                firstFree = 0;
                if (wrapped) return 0;
                wrapped = true;
            }
        } while (!flags[firstFree].free);
        flags[firstFree].free = 0;
        flags[firstFree].id++;
        return &objects[firstFree];
    }
    // 0x639be0 (task pool)
    void Delete(T* p) {
        int i = p - objects;
        flags[i].free = 1;
        if (i < firstFree) firstFree = i;
    }
};
