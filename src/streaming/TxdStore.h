#pragma once
// Declarations of TxdStore.cpp's functions that other units call.

bool StartLoadTxd_765f80(int slot, char* stream);  // 0x765f80
bool FinishLoadTxd_766480(int slot, char* stream); // 0x766480

// Defined in TxdStore.cpp
int FindTxdSlot(const char* name); // 0x765ea0
void PushCurrentTxd(); // 0x765cd0
void SetCurrentTxd(int slot); // 0x766020
void PopCurrentTxd(); // 0x765ce0
void AddTxdRef(int slot); // 0x766060
void ReleaseTxdAndRemoveIfUnused(int slot); // 0x766090
