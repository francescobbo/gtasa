#pragma once
// CScriptedTasks: shared class of the units' copies CScriptedTasks_46ad, CScriptedTasks_4703 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is a copy's size check.
class CScriptedTasks {
public:
    char pad_0[0x14];
};
typedef char CScriptedTasks_size_check[sizeof(CScriptedTasks) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
