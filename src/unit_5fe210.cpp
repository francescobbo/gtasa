// Unit 0x5fe210–0x605a20: reconstructed game code.
#include <stddef.h> // intptr_t

class CNextBulkCall_568cf0 {
public:
    void Call(void *); // 0x568cf0
};
class CNextBulkCall_5ff890 {
public:
    unsigned char Call(int); // 0x5ff890
};
class CNextBulkCall_6025c0 {
public:
    int Call(int); // 0x6025c0
};
class CNextBulkCall_604eb0 {
public:
    void Call(int, int); // 0x604eb0
};
unsigned int * NextBulkCall_7771e0(int, char); // 0x7771e0

// Field offsets follow the original object layout.
class CNextBulkView_5fe210 {
public:
    void Func_604ce0(float param_2);
    void Func_604fc0();
};

// 0x604ce0
void CNextBulkView_5fe210::Func_604ce0(float param_2) {
    int param_1 = (intptr_t)this;
    unsigned char bVar1;
    unsigned int *pvVar2;

    *(float *)(param_1 + 0x73c) = param_2;
    *(unsigned int *)(param_1 + 0x46c) = *(unsigned int *)(param_1 + 0x46c) & 0xffffffdf | 0x10;
    *(unsigned int *)(param_1 + 0x748) = 0;
    if (*(void **)(param_1 + 0x738) != (void *)0x0) {
      ((CNextBulkCall_568cf0*)(*(void **)(param_1 + 0x738)))->Call((void *)((unsigned int *)(param_1 + 0x738)));
    }
    *(unsigned int *)(param_1 + 0x738) = 0;
    if ((*(unsigned int *)(param_1 + 0x46c) & 0x4000000) != 0) {
      *(unsigned int *)(param_1 + 0x528) = *(unsigned int *)(param_1 + 0x528) & 0xfffffffb;
    }
    bVar1 = ((CNextBulkCall_5ff890*)((void *)param_1))->Call((int)(*(int *)(param_1 + 0x5a0 + *(char *)(param_1 + 0x718) * 0x1c)));
    pvVar2 = NextBulkCall_7771e0((int)(*(int *)(param_1 + 0x5a0 + *(char *)(param_1 + 0x718) * 0x1c)), (char)(bVar1));
    bool bFlag = (bool)((pvVar2[6] >> 1) & 1);
    if (bFlag) {
      *(unsigned int *)(param_1 + 0x528) = *(unsigned int *)(param_1 + 0x528) | 4;
      return;
    }
    *(unsigned int *)(param_1 + 0x528) = *(unsigned int *)(param_1 + 0x528) & 0xfffffffb;
    return;
}

// 0x604fc0
void CNextBulkView_5fe210::Func_604fc0() {
    int param_1 = (intptr_t)this;
    void *pvVar1;

    if ((*(char *)(param_1 + 0x484) != '\x02') &&
       (*(int *)(param_1 + 0x5a0 + *(char *)(param_1 + 0x718) * 0x1c) == 0)) {
      switch(*(unsigned int *)(param_1 + 0x598)) {
      case 0x11:
      case 0x14:
      case 0x16:
        if (((*(unsigned short *)(param_1 + 0x20) & 0x3ff) < 200) && (*(int *)(param_1 + 0x710) == 0x37)) {
          ((CNextBulkCall_604eb0*)((void *)param_1))->Call((int)(4), (int)(0x32));
          pvVar1 = NextBulkCall_7771e0((int)(4), (char)('\x01'));
          ((CNextBulkCall_6025c0*)((void *)param_1))->Call((int)(*(int *)((intptr_t)pvVar1 + 0x14)));
        }
        if (((*(unsigned short *)(param_1 + 0x20) & 0x3ff) < 400) && (*(int *)(param_1 + 0x710) == 0x37)) {
          ((CNextBulkCall_604eb0*)((void *)param_1))->Call((int)(0x16), (int)(0x32));
          pvVar1 = NextBulkCall_7771e0((int)(0x16), (char)('\x01'));
          ((CNextBulkCall_6025c0*)((void *)param_1))->Call((int)(*(int *)((intptr_t)pvVar1 + 0x14)));
          return;
        }
        break;
      case 7:
      case 8:
      case 9:
      case 10:
      case 0xb:
      case 0xc:
      case 0xd:
      case 0xe:
      case 0xf:
      case 0x10:
        if (((*(unsigned short *)(param_1 + 0x20) & 0x3ff) < 400) && (*(int *)(param_1 + 0x710) == 0x37)) {
          ((CNextBulkCall_604eb0*)((void *)param_1))->Call((int)(0x16), (int)(0x32));
          pvVar1 = NextBulkCall_7771e0((int)(0x16), (char)('\x01'));
          ((CNextBulkCall_6025c0*)((void *)param_1))->Call((int)(*(int *)((intptr_t)pvVar1 + 0x14)));
        }
        break;
      }
    }
    return;
}

class CBranchBulkCall_5600f0 {
public:
    void Call(void *); // 0x5600f0
};
class CBranchBulkCall_560570 {
public:
    void Call(); // 0x560570
};
class CBranchBulkCall_568cf0 {
public:
    void Call(void *); // 0x568cf0
};
class CBranchBulkCall_6025c0 {
public:
    int Call(int); // 0x6025c0
};
class CBranchBulkCall_626880 {
public:
    void Call(); // 0x626880
};
class CBranchBulkCall_568e60 {
public:
    void Call(void *); // 0x568e60
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern double gBranchDraft_8a1de8; // 0x8a1de8
extern double gBranchDraft_8a3520; // 0x8a3520
extern float gBranchDraft_8a4448; // 0x8a4448
extern float gBranchDraft_8b6e88; // 0x8b6e88
extern unsigned int gBranchDraft_c0fd74; // 0xc0fd74
int * BranchBulkCall_4de870(void *, int, int, float); // 0x4de870
unsigned int * BranchBulkCall_7771e0(int, char); // 0x7771e0

// Field offsets follow the original object layout.
class CBranchBulkView_5fe210 {
public:
    void Func_603eb0(unsigned int param_2);
    void Func_604310();
};

// 0x603eb0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_5fe210::Func_603eb0(unsigned int param_2) {
    int param_1 = (intptr_t)this;
    unsigned int *puVar1;
    int iVar2;

    if (((((*(unsigned int *)(param_1 + 0x46c) & 0x600) == 0) &&
         (iVar2 = *(int *)(param_1 + 0x530), iVar2 != 0x36)) && (iVar2 != 0x37)) &&
       ((iVar2 != 0x3f &&
        (*(unsigned int *)(param_1 + 0x530) = 2, *(unsigned int *)(param_1 + 0x748) < gBranchDraft_c0fd74)))) {
      *(unsigned int *)(param_1 + 0x46c) = *(unsigned int *)(param_1 + 0x46c) & 0xfffffff7 | 4;
      puVar1 = (unsigned int *)(param_1 + 0x738);
      if (*(void **)(param_1 + 0x738) != (void *)0x0) {
        ((CBranchBulkCall_568cf0*)(*(void **)(param_1 + 0x738)))->Call((void *)(puVar1));
      }
      *puVar1 = param_2;
      ((CBranchBulkCall_568e60*)(param_2))->Call(puVar1);
      *(float *)(param_1 + 0x73c) = gBranchDraft_8a4448;
      *(unsigned int *)(param_1 + 0x748) = 0;
      if (((*(int *)(param_1 + 0x530) != 0x32) && (*(int *)(param_1 + 0x530) != 0x3a)) &&
         ((*(unsigned int *)(param_1 + 0x46c) & 0x4000000) == 0)) {
        *(unsigned int *)(param_1 + 0x528) = *(unsigned int *)(param_1 + 0x528) & 0xfffffffd;
      }
    }
    return;
}

// 0x604310
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_5fe210::Func_604310() {
    int param_1 = (intptr_t)this;
    int iVar1;
    float fVar2;
    float fVar3;
    void *pvVar4;

    pvVar4 = *(void **)(param_1 + 0xfc);
    *(unsigned int *)(param_1 + 0xfc) = 0;
    if (*(int *)(param_1 + 0x530) == 0x36) {
      *(void **)(param_1 + 0x128) = pvVar4;
      fVar2 = (float)gBranchDraft_8a1de8;
      if (*(int *)((intptr_t)pvVar4 + 0x14) == 0) {
        ((CBranchBulkCall_560570*)(pvVar4))->Call();
        ((CBranchBulkCall_5600f0*)((void *)((intptr_t)pvVar4 + 4)))->Call((void *)(*(void **)((intptr_t)pvVar4 + 0x14)));
      }
      iVar1 = *(int *)((intptr_t)pvVar4 + 0x14);
      fVar3 = (float)gBranchDraft_8a3520;
      (gta_missing_at(0x6043c3, "unwritten call in bulk reconstruction"));
      *(unsigned int *)(param_1 + 0x46c) = *(unsigned int *)(param_1 + 0x46c) & 0xfffffffe;
      return;
    }
    if (*(int *)(param_1 + 0x530) != 0x37) {
      BranchBulkCall_4de870((void *)(*(void **)(param_1 + 0x18)), (int)(*(int *)(param_1 + 0x4d4)), (int)(3), (float)(gBranchDraft_8b6e88));
      *(unsigned int *)(param_1 + 0x1c) = *(unsigned int *)(param_1 + 0x1c) | 1;
      if (*(int *)(param_1 + 0x70c) != 0x37) {
        *(unsigned int *)(param_1 + 0x5a8 + *(char *)(param_1 + 0x718) * 0x1c) = 0;
        *(unsigned int *)(param_1 + 0x5ac + *(char *)(param_1 + 0x718) * 0x1c) = 0;
        pvVar4 = BranchBulkCall_7771e0((int)(*(int *)(param_1 + 0x70c)), (char)('\x01'));
        ((CBranchBulkCall_6025c0*)((void *)param_1))->Call((int)(*(int *)((intptr_t)pvVar4 + 0x14)));
        *(unsigned int *)(param_1 + 0x5ac + *(char *)(param_1 + 0x718) * 0x1c) =
             *(unsigned int *)(param_1 + 0x784);
        *(unsigned int *)(param_1 + 0x70c) = 0x37;
      }
      if ((*(int *)(param_1 + 0x598) == 0) || (*(int *)(param_1 + 0x598) == 1)) {
        ((CBranchBulkCall_626880*)((void *)param_1))->Call();
      }
    }
    return;
}
