// Unit 0x5bb500–0x5bb5d7: reconstructed game code.

class CVtBulkCall_5b6510 {
public:
    void Call(); // 0x5b6510
};
extern void* gDraftVtable_8b1ecc[]; // 0x8b1ecc
void VtBulkCall_5b9120(int); // 0x5b9120

// Field offsets follow the original object layout.
class CVtBulkView_5bb500 {
public:
    unsigned int * Func_5bb5b0(unsigned char param_2);
};

// 0x5bb5b0
unsigned int * CVtBulkView_5bb500::Func_5bb5b0(unsigned char param_2) {
    unsigned int *param_1 = (unsigned int *)this;
    *param_1 = (unsigned int)gDraftVtable_8b1ecc;
    ((CVtBulkCall_5b6510*)(param_1))->Call();
    if ((param_2 & 1) != 0) {
      VtBulkCall_5b9120((int)((int)param_1));
    }
    return param_1;
}
