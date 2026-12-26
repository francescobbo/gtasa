#pragma once
// Declarations of Formation.cpp's functions that other units call.
class CTask;

// flags a task of type 1019..1021 in *a; *b is only cleared
void FlagTaskType1019To1021(CTask* t, bool* a, bool* b); // 0x6c7bc0
char* ClearTaskFlags(CTask* task, char* flagA, char* flagB); // 0x6c7bf0 clears both flags
char GetTaskMoveState(CTask* t);                             // 0x6c7c70
