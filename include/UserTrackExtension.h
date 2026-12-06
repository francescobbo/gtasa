#pragma once
// UserTrackExtension: one row of gUserTrackExtensions_93bea0 (AEUserTracks.cpp): a file extension and its decoder.
struct UserTrackExtension {
    char extension[8];
    int decoder;
};
typedef char UserTrackExtension_size_check[sizeof(UserTrackExtension) == 12 || sizeof(void*) != 4 ? 1 : -1];
