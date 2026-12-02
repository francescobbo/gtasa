#pragma once
// CFrontEndAudio: shared class of the units' copies CFrontEndAudio_440, CFrontEndAudio_4504, CFrontEndAudio_4590, CFrontEndAudio_4a2 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CFrontEndAudio {
public:
    void ReportFrontendAudioEvent(int ev, float a, float b); // 0x512f80  (from Darkel.cpp)
};
