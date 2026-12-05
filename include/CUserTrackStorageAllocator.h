#pragma once
// CUserTrackStorageAllocator: allocates the storage of a user-track entry vector (AEUserTracks.cpp).
// The original calls it with ecx = the caller's this + 0xc (a thiscall member of another object; this is unused).
struct CUserTrackStorageAllocator {
    __declspec(noinline) void* Allocate(unsigned int count); // 0x4ffcb0
};
