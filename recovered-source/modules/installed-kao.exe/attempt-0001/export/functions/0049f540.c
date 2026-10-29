/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0049f540 FUN_0049f540
 * Signature and identifiers may be inferred. Body: 0049f540-0049f6d0
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0049f540(int param_1)

{
  uint uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int *piVar5;
  int iVar6;
  float10 fVar7;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  if (DAT_005e3564 == 0) {
    iVar6 = 0;
    piVar5 = &DAT_005ccfb0;
    do {
      if (((piVar5[-4] != 0) && (*piVar5 == *(int *)(param_1 + 0x3c))) && (0.1 < (float)piVar5[-3]))
      {
        iVar6 = iVar6 + 1;
      }
      piVar5 = piVar5 + 9;
    } while ((int)piVar5 < 0x5cd430);
    if ((iVar6 < 7) || (*(int *)(param_1 + 0x38) != -1)) {
      uVar1 = *(uint *)(param_1 + 0x30);
      if ((uVar1 & 2) != 0) {
        return 1;
      }
      if (((uVar1 & 4) != 0) &&
         (fVar2 = *(float *)(param_1 + 4) - _DAT_005e7d20,
         fVar4 = *(float *)(param_1 + 8) - _DAT_005e7d24,
         fVar3 = *(float *)(param_1 + 0xc) - _DAT_005e7d28,
         SQRT(fVar2 * fVar2 + fVar4 * fVar4 + fVar3 * fVar3) <= *(float *)(param_1 + 0x2c))) {
        return 1;
      }
      if ((uVar1 & 1) != 0) {
        local_c = *(float *)(param_1 + 0x10);
        local_4 = *(float *)(param_1 + 0x18);
        local_8 = *(float *)(param_1 + 0x14);
        local_18 = *(float *)(param_1 + 0x1c);
        local_10 = *(float *)(param_1 + 0x24);
        local_14 = *(float *)(param_1 + 0x20);
        if (((((local_c <= _DAT_005e7d20) && (_DAT_005e7d20 <= local_18)) &&
             (local_8 <= _DAT_005e7d24)) &&
            ((_DAT_005e7d24 <= local_14 && (local_4 <= _DAT_005e7d28)))) &&
           (_DAT_005e7d28 <= local_10)) {
          return 1;
        }
        fVar7 = (float10)thunk_FUN_0049ed10(&local_c,&local_18);
        if (fVar7 <= (float10)*(float *)(param_1 + 0x2c) + (float10)700.0) {
          return 1;
        }
      }
    }
  }
  return 0;
}

