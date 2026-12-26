#pragma once
// CTimeInfo: shared class of the units' copies CTimeInfo_4ce, CTimeInfo_5ce (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CTimeInfo {
public:
    CTimeInfo() : otherModel(-1) {}
    void Func_5cdb30(char on, char off); // 0x5cdb30 (setters of the first two bytes; on / off hours of a time object)
    void Func_5cdb50(short other);       // 0x5cdb50
    int GetTimeOn() { return on; }
    int GetTimeOff() { return off; }
    CTimeInfo* FindOtherTimeModel(const char* name); // 0x4ce780 the day/night twin (_nt <-> _dy): links this one to it
    unsigned char on;                    // +0x0 (0x5cdb30)
    unsigned char off;                   // +0x1 (0x5cdb30)
    short otherModel;                    // +0x2 (0x5cdb50)
};

extern int gTimeCycleIndex; // 0xc0d064
