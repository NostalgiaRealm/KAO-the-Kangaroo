// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0041c330

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0041c330(int param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  if (((_DAT_004c743c <= _DAT_004cf1a4) && (*(int *)(param_1 + 600) < 2)) && (DAT_005ab00c != -1)) {
    thunk_FUN_004964a0(DAT_005ab00c,&local_18,&local_c);
    fVar1 = DAT_00578d24 - *(float *)(param_1 + 8);
    fVar2 = DAT_00578d28 - *(float *)(param_1 + 0xc);
    fVar3 = DAT_00578d2c - *(float *)(param_1 + 0x10);
    if (SQRT(fVar2 * fVar2 + fVar1 * fVar1 + fVar3 * fVar3) <
        SQRT((local_18 - local_c) * (local_18 - local_c) +
             (local_14 - local_8) * (local_14 - local_8) +
             (local_10 - local_4) * (local_10 - local_4)) * (float)_DAT_004c73b8) {
      return 1;
    }
  }
  return 0;
}


