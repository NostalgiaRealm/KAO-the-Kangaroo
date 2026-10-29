// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004234e0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 FUN_004234e0(float *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                    undefined4 param_5)

{
  float fVar1;
  float fVar2;
  int iVar3;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  local_14 = DAT_004cf658 * _DAT_004c70e0;
  local_c = local_14 * *param_1;
  local_8 = local_14 * param_1[1];
  local_10 = 0.0;
  local_4 = local_14 * param_1[2];
  iVar3 = thunk_FUN_00423310(param_2,param_3,param_4,param_5,&local_c);
  if (iVar3 == 0) {
    if ((float)_DAT_004c75e8 <= ABS(local_14)) {
      do {
        fVar1 = (local_14 + local_10) * _DAT_004c714c;
        local_c = fVar1 * *param_1;
        local_8 = fVar1 * param_1[1];
        local_4 = fVar1 * param_1[2];
        iVar3 = thunk_FUN_00423310(param_2,param_3,param_4,param_5,&local_c);
        fVar2 = fVar1;
        if (iVar3 != 0) {
          fVar2 = local_14;
          local_10 = fVar1;
        }
        local_14 = fVar2;
      } while ((float)_DAT_004c75e8 <= ABS(local_14 - local_10));
    }
    return (float10)local_14;
  }
  return (float10)_DAT_004c7084;
}


