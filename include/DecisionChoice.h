#pragma once
// name inferred from behaviour (no RTTI: it is a local of CDecision::MakeDecision, 0x620600):
// a decision's candidate responses with cumulative probabilities.
struct CDecisionChoice {
    void Choose(int preferred, short* type, int* index); // 0x61caa0
    void Func_61ca30(const int* src, const unsigned char* weights, int count); // 0x61ca30
    void Func_620740();                                  // 0x620740 the default choice
    int types[6];                                        // +0x0
    float cum[6];                                        // +0x18 ascending, the last 1
    int count;                                           // +0x30
};
typedef char CDecisionChoice_size_check[sizeof(CDecisionChoice) == 0x34 || sizeof(void*) != 4 ? 1 : -1];
