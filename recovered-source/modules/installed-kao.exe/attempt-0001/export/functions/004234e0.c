/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004234e0 FUN_004234e0
 * Signature and identifiers may be inferred. Body: 004234e0-004235e0
 * Decompiler message: 
 */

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
  
  fVar2 = DAT_004cf658 * 100.0;
  local_c = fVar2 * *param_1;
  local_8 = fVar2 * param_1[1];
  local_10 = 0.0;
  local_4 = fVar2 * param_1[2];
  iVar3 = thunk_FUN_00423310(param_2,param_3,param_4,param_5,&local_c);
  fVar1 = fVar2;
  if (iVar3 != 0) {
    return (float10)0.0;
  }
  while (0.1 <= ABS(fVar1)) {
    fVar1 = (fVar2 + local_10) * 0.5;
    local_c = fVar1 * *param_1;
    local_8 = fVar1 * param_1[1];
    local_4 = fVar1 * param_1[2];
    iVar3 = thunk_FUN_00423310(param_2,param_3,param_4,param_5,&local_c);
    local_14 = fVar1;
    if (iVar3 != 0) {
      local_14 = fVar2;
      local_10 = fVar1;
    }
    fVar2 = local_14;
    fVar1 = local_14 - local_10;
  }
  return (float10)fVar2;
}

