/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f77 thunk_FUN_0041c330
 * Signature and identifiers may be inferred. Body: 00402f77-00402f7b
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_0041c330(int param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  if (((320.0 <= _DAT_004cf1a4) && (*(int *)(param_1 + 600) < 2)) && (DAT_005ab00c != -1)) {
    thunk_FUN_004964a0(DAT_005ab00c,&fStack_18,&fStack_c);
    fVar1 = DAT_00578d24 - *(float *)(param_1 + 8);
    fVar2 = DAT_00578d28 - *(float *)(param_1 + 0xc);
    fVar3 = DAT_00578d2c - *(float *)(param_1 + 0x10);
    if (SQRT(fVar2 * fVar2 + fVar1 * fVar1 + fVar3 * fVar3) <
        SQRT((fStack_18 - fStack_c) * (fStack_18 - fStack_c) +
             (fStack_14 - fStack_8) * (fStack_14 - fStack_8) +
             (fStack_10 - fStack_4) * (fStack_10 - fStack_4)) * 0.4) {
      return 1;
    }
  }
  return 0;
}

