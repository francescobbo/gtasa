#pragma once
// name inferred from behaviour: the data record of GetFrameById (0x4cf420) and its callback FindFrameByIdCB
// (0x4cf3b0), which searches a clump's frame hierarchy for an id and stores the frame it finds
struct FrameSearch {
    int id;     // +0x0 the hierarchy id asked for
    void* found; // +0x4 the frame, or 0
};
typedef char FrameSearch_size_check[sizeof(FrameSearch) == 0x8 || sizeof(void*) != 4 ? 1 : -1];
