#pragma once
// One 0x14-byte element of the scripted-task table g_c98580 (0xc98580, see CScriptedTasks_46ad in
// src/unit_46ad39.cpp). Fields from the two methods below: +0x4 CEvent*, +0x8 CTask*, +0x10 int.
// The copy CScriptedEventLink_4c in src/unit_4c12b0.cpp declares the same two addresses.
class CEvent;
class CTask;
class CScriptedEventLink {
public:
    void Func_624e80(CEvent* e); // 0x624e80
    void Func_624ea0(CTask* t);  // 0x624ea0
    char pad_0[4];
    CEvent* field_4; // +0x4
    CTask* field_8;  // +0x8
    char pad_c[4];
    int field_10; // +0x10
};
