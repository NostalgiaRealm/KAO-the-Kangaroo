/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004099c0 FUN_004099c0
 * Signature and identifiers may be inferred. Body: 004099c0-00409ce7
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004099c0(int param_1,float param_2,undefined4 param_3)

{
  float *pfVar1;
  float fVar2;
  int iVar3;
  uint uVar4;
  float10 extraout_ST0;
  float10 fVar5;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_4;
  
  if (*(char *)(param_1 + 0x60) == '\x03') {
    param_2 = 0.0;
  }
  pfVar1 = (float *)(param_1 + 8);
  local_24 = *pfVar1;
  local_20 = *(float *)(param_1 + 0xc);
  local_1c = *(float *)(param_1 + 0x10);
  iVar3 = thunk_FUN_004a3d20(&local_24,param_3);
  if (iVar3 != 0) {
    local_18 = param_2;
    local_14 = param_2;
    local_10 = param_2;
    thunk_FUN_004a3770(&local_24,pfVar1,&local_18,param_3,*(undefined4 *)(param_1 + 0x21c));
  }
  if (*(int *)(param_1 + 0x120) == 0) {
    *(float *)(param_1 + 0xc) = local_20;
  }
  fpatan((float10)local_24 - (float10)*pfVar1,
         (float10)local_1c - (float10)*(float *)(param_1 + 0x10));
  iVar3 = __ftol();
  DAT_00513bc8 = (float)(extraout_ST0 - (float10)(iVar3 * 0x168));
  _DAT_00513bc4 = ABS(DAT_00513bc8 - *(float *)(param_1 + 0x24));
  if (0.01 <= param_2) {
    if ((param_2 + param_2 < _DAT_00513bc4) && (*(int *)(param_1 + 0x2c4) != 0)) {
      param_2 = 2.0 / _DAT_00513bc4;
      _DAT_00513bc4 = _DAT_00513bc4 * param_2;
    }
  }
  else {
    _DAT_00513bc4 = 0.0;
  }
  fVar2 = *(float *)(param_1 + 0x24);
  if (ABS(fVar2 - DAT_00513bc8) <= 360.0 - ABS(fVar2 - DAT_00513bc8)) {
    if (DAT_00513bc8 < fVar2) {
      fVar2 = -1.0;
      goto LAB_00409b68;
    }
    if (fVar2 < DAT_00513bc8) {
      fVar2 = 1.0;
      goto LAB_00409b68;
    }
  }
  else {
    if (DAT_00513bc8 < fVar2) {
      fVar2 = 1.0;
      goto LAB_00409b68;
    }
    if (fVar2 < DAT_00513bc8) {
      fVar2 = -1.0;
      goto LAB_00409b68;
    }
  }
  fVar2 = 0.0;
LAB_00409b68:
  _DAT_00513bc4 = _DAT_00513bc4 * fVar2;
  local_14 = 0.0;
  DAT_00513bc8 = _DAT_00513bc4 + *(float *)(param_1 + 0x24);
  fVar5 = (float10)fsin((float10)DAT_00513bc8 * (float10)0.017453292519943295);
  local_18 = (float)((float10)param_2 * (float10)0.5 * fVar5);
  fVar5 = (float10)fcos((float10)DAT_00513bc8 * (float10)0.017453292519943295);
  local_10 = (float)((float10)param_2 * (float10)0.5 * fVar5);
  local_4 = local_10 * 16.0;
  local_24 = local_18 * 16.0 + *pfVar1;
  local_1c = local_4 + *(float *)(param_1 + 0x10);
  local_20 = *(float *)(param_1 + 0xc) + 45.0;
  if (*(int *)(param_1 + 0x220) == 0) {
    if (((*(int *)(param_1 + 0x224) == 0) && (*(int *)(param_1 + 0x230) != 0)) &&
       (iVar3 = thunk_FUN_00409840(local_24,local_20,local_1c,0x41000000,0x41000000,0x41000000,
                                   *(undefined4 *)(param_1 + 0x120)), iVar3 != 0)) {
      *(undefined4 *)(param_1 + 0x220) = 300;
      *(int *)(param_1 + 0x21c) = -*(int *)(param_1 + 0x21c);
      return;
    }
  }
  else {
    *(int *)(param_1 + 0x220) = *(int *)(param_1 + 0x220) + -1;
  }
  *pfVar1 = local_18 + *pfVar1;
  *(float *)(param_1 + 0xc) = local_14 + *(float *)(param_1 + 0xc);
  *(float *)(param_1 + 0x10) = local_10 + *(float *)(param_1 + 0x10);
  *(float *)(param_1 + 0x24) = DAT_00513bc8;
  uVar4 = __ftol();
  *(uint *)(param_1 + 0x18) = uVar4 & 0x1fff;
  return;
}

