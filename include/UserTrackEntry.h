#pragma once
// UserTrackEntry: one 12-byte entry of the user-track table (sa-utrax.dat, AEUserTracks.cpp).
struct UserTrackEntry {
    int offset; // 32-bit on-disk offset
    unsigned length;
    int decoder;
};
typedef char UserTrackEntry_size_check[sizeof(UserTrackEntry) == 12 || sizeof(void*) != 4 ? 1 : -1];
