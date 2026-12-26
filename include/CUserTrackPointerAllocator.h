#pragma once
// CUserTrackPointerAllocator: element helpers of the user-track pointer vectors (AEUserTracks.cpp). Name from
// behaviour (operations, not a recovered template spelling); the layout is not proved (a member of a bigger
// object: MoveElements reaches a storage allocator at this + 0xc).
struct UserTrackEntry;

class CUserTrackPointerAllocator {
public:
    void Deallocate(UserTrackEntry** address, int count);                                                       // 0x4ff880
    UserTrackEntry** ConstructElement(UserTrackEntry** destination, UserTrackEntry* const* source);             // 0x4ff950
    UserTrackEntry** CopyElement(UserTrackEntry** destination, UserTrackEntry* const* source);                  // 0x4ffd40
    UserTrackEntry** MoveElements(UserTrackEntry** first, UserTrackEntry** last, UserTrackEntry** destination); // 0x4ffdd0
};
