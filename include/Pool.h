#pragma once
// operator delete[] / new[] here compile to ??_V / ??_U (0x8533b5 / 0x852ef2) in units that include <new>, to the
// scalar ??3 / ??2 (0x8534bd / 0x8535ae) in the others: the unit chooses, as in the original (no declaration here).
// Fixed-size object pool (names ours). Out-of-line instances for the task pool (0x80-byte slots)
// are in the CTask unit (0x639af0-0x639be0); Delete is also inlined into the CEvent scalar
// deleting dtors (0x4c0bb0). Each slot has a flag byte: bit 7 = free, bits 0-6 a counter bumped
// on every allocation (New updates it with the xor/and-0x7f bitfield sequence, 0x639bb7).
union PoolFlags {
    struct {
        unsigned char id : 7;
        unsigned char free : 1;
    };
    unsigned char byte; // the whole flag byte (a handle's low byte is the id with the free bit)
};

// Flag accessors as free inline templates, not members: an explicit instantiation would emit
// members out of line, and the task pool's object has no such copies (0x639ae0-0x639be0).
template <class P>
inline bool PoolIsFree(P* p, int i) { return p->flags[i].free; }
template <class P>
inline int PoolGetId(P* p, int i) { return p->flags[i].id; }
template <class P>
inline void PoolSetFree(P* p, int i, char v) {
    if (v) {
        p->flags[i].free = 1;
        return;
    }
    p->flags[i].free = 0;
}
template <class P>
inline void PoolSetId(P* p, int i, char id) { p->flags[i].id = id; }

// Pool storage may be larger than its public base type (the ped pool holds cops too).
class CPed;
class CCopPed;
template <class T> union PoolStorageBytes {
    char bytes[sizeof(T)];
    void* alignment; // pointer-aligned storage for polymorphic objects
};
template <class T> struct ObjectPoolStorage { typedef T Type; };
template <> struct ObjectPoolStorage<CPed> { typedef PoolStorageBytes<CCopPed> Type; };

template <class T>
struct ObjectPool {
    typedef typename ObjectPoolStorage<T>::Type SlotType;
    SlotType* objects; // +0x0
    PoolFlags* flags; // +0x4, one per slot
    int size;         // +0x8
    int firstFree;    // +0xc, search start for New, lowered by Delete
    bool ownsArrays;  // +0x10, objects/flags were allocated by the pool (Flush frees them)
    bool creating;    // +0x11, set while the object pool's Create functions allocate (0x5b9160) (name from behaviour)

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

    // 0x442540 (entry/exit pool), 0x405b30 (IPL pool), 0x41be60 (collision pool): Flush, then operator
    // delete(this) when bit 0 of flags is set, returns this: the shape of a scalar deleting
    // destructor, but the pool has no vtable (name ours, from behaviour)
    ObjectPool* ScalarDeleting(char flags) {
        Flush();
        if (flags & 1) operator delete(this);
        return this;
    }

    // 0x5b6490 (object pool) (name from behaviour)
    void SetCreating(bool v) { creating = v; }
    // 0x639ae0 (task pool)
    int GetSize() { return size; }
    // 0x639af0 (task pool)
    T* GetAt(int i) { return flags[i].free ? 0 : (T*)&objects[i]; }
    // 0x639b10 (task pool)
    int GetId(int i) { return flags[i].id; }
    // 0x404880 (IPL pool), 0x4048c0 / 0x404950 (building / dummy pool): slot index of p (name ours)
    int GetIndex(T* p) { return (SlotType*)p - objects; }
    // 0x4049b0 (vehicle pool), 0x4049e0 (ped pool), 0x46a0d0 (object pool): the slot of a handle
    // ((index << 8) + the slot's flags byte), 0 when the byte differs (name from gta-reversed)
    T* GetAtRef(int ref) {
        if ((signed char)flags[ref >> 8].byte == (char)ref)
            return (T*)&objects[ref >> 8];
        return 0;
    }
    // the flag byte of slot i (bit 7 free, bits 0-6 the id: the low byte of a handle) (name ours)
    unsigned char GetFlagsByte(int i) { return flags[i].byte; }
    // 0x46a100 (object pool): the handle of a slot (name from gta-reversed)
    int GetRef(T* p) {
        int index = (SlotType*)p - objects;
        return (index << 8) + flags[index].byte;
    }
    // 0x404a10 (name ours)
    bool IsFreeAt(int i) { return flags[i].free; }
    // 0x404a50 (name ours)
    void SetFreeAt(int i, bool v) {
        if (v) {
            flags[i].free = 1;
            return;
        }
        flags[i].free = 0;
    }
    // 0x404a80 (name ours)
    void SetIdAt(int i, unsigned char id) { flags[i].id = id; }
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
        return (T*)&objects[firstFree];
    }
    bool IsValidPointer(T* object) {
        // The pointer may come from outside this pool: its element distance may be out of range.
        int index = (int)((SlotType*)object - objects);
        if (index < 0 || index >= size)
            return false;
        // sic: the original tests the free bit as ((byte >> 7) ^ 0xff) & 1
        unsigned char b = flags[index].byte;
        b >>= 7;
        b = ~b;
        b &= 1;
        return b;
    }

    // 0x639be0 (task pool)
    void Delete(T* p) {
        int i = (SlotType*)p - objects;
        flags[i].free = 1;
        if (i < firstFree) firstFree = i;
    }
    // 0x5b64c0 (object pool): slot handle >> 8 used, with the handle's id; firstFree back to the
    // first free slot (name from behaviour)
    void SetUsedAt(int handle) {
        int i = handle >> 8;
        PoolSetFree(this, i, false);
        PoolSetId(this, i, handle);
        for (firstFree = 0; !PoolIsFree(this, firstFree); firstFree++);
    }
    // 0x5b8db0 (object pool): that slot (name from behaviour)
    T* NewAt(int handle) {
        T* p = (T*)&objects[handle >> 8];
        SetUsedAt(handle);
        return p;
    }
    // 0x5b8ea0 (object pool): p is a used slot of this pool (name from behaviour)
    bool IsValidPtr(T* p) {
        int i = (SlotType*)p - objects;
        if (i >= 0 && i < size)
            return flags[i].free ? false : true;
        return false;
    }
    // 0x5c0090 (octree pool): the pool over the caller's arrays, every slot free (name from behaviour)
    void Init(int n, T* objs, PoolFlags* fl) {
        objects = (SlotType*)objs;
        flags = fl;
        ownsArrays = false;
        size = n;
        firstFree = -1;
        for (int i = 0; i < n; i++) {
            flags[i].byte |= 0x80;
            flags[i].byte &= 0x80;
        }
    }
};
