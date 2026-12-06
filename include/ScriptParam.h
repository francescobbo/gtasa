#pragma once
// One script command parameter: the interpreter collects an int or a float into the same 4 bytes, and each
// command reads the member its opcode means (name and members from gta-reversed's tScriptParam).
union tScriptParam {
    int iParam;
    unsigned int uParam;
    float fParam;
};
typedef char tScriptParam_size_check[sizeof(tScriptParam) == 4 || sizeof(void*) != 4 ? 1 : -1];
extern tScriptParam gScriptParams[32]; // 0xabb610
