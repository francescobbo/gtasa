#pragma once

class CUnk_unit_44a000 {
public:
    unsigned int Func_44c480(int param_2);
    void Func_450200(unsigned int param_2);
    void Func_451c30(int param_2);
    void Func_4520f0(char param_2);
    unsigned int Func_4527c0(float param_2, float param_3, float* param_4, unsigned int param_5, unsigned int param_6, float* param_7);
    unsigned int* Func_4533f0(unsigned int* param_2, float param_3, float param_4, float param_5, unsigned int param_6, float param_7, unsigned int param_8, unsigned int param_9, int param_10, unsigned int param_11, unsigned int param_12, unsigned int* param_13);
    int Func_453650(float* param_2, float param_3, char param_4, int param_5, int param_6, char param_7, unsigned int param_8, char param_9, unsigned int param_10, int); // 0x453650 ret 0x28: last arg never read
    void Func_453a60(float param_2, float param_3, float param_4, char param_5, unsigned int* param_6, unsigned int* param_7, float* param_8, float param_9, float param_10, char param_11, unsigned int param_12, unsigned char param_13);
    unsigned int Func_454080(unsigned int param_2, unsigned int param_3, unsigned int param_4);
    float* Func_454110(float* param_2, unsigned int param_3, unsigned char* param_4);
    float* Func_4542d0(float* param_2, unsigned int param_3, unsigned int param_4, float* param_5, unsigned char* param_6); // param_4: a node address (area | index << 16)
    void Func_454fc0(unsigned short* param_2, unsigned int param_3, unsigned int param_4);
    void Func_455ff0(unsigned short* param_2);
    bool Func_4582f0(float x, float y, float unused); // 0x4582f0 ret 0xc: third arg never read
    int Func_458340(float param_2, float param_3);
    int Func_458620(const float* pos); // 0x458620 nearest free record to pos (2d)
    void Func_4586d0();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x4];
    int field_4;          // +0x4
};
