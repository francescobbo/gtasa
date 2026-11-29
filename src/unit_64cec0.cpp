// Unit 0x64cec0–0x64d340: reconstructed game code.

class CNextBulkCall_60bd00 {
public:
    int Call(short, int, float, char, char, char); // 0x60bd00
};
class CNextBulkCall_64ca10 {
public:
    int Call(int); // 0x64ca10
};

// Field offsets follow the original object layout.
class CNextBulkView_64cec0 {
public:
    void Func_64cf30(void *param_2);
};

// 0x64cf30
void CNextBulkView_64cec0::Func_64cf30(void *param_2) {
    int param_1 = (int)this;
    ((CNextBulkCall_60bd00*)(param_2))->Call((short)(0xcd), (int)(0), (float)(1.0), (char)('\0'), (char)('\0'), (char)('\0'));
    ((CNextBulkCall_64ca10*)(param_1))->Call((int)((int)param_2));
    return;
}
