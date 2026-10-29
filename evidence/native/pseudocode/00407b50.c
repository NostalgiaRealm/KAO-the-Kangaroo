// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00407b50

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00407b50(undefined4 *param_1,float param_2)

{
  float fVar1;
  float fVar2;
  uint uVar3;
  undefined4 uVar4;
  float local_3c;
  float local_38;
  float local_34;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  local_38 = DAT_00578d28 + _DAT_004c7114;
  local_3c = DAT_00578d24;
  local_34 = DAT_00578d2c;
  uVar3 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
  thunk_FUN_0043c540(*param_1,&local_24,&local_18,param_1[0xc],(uint)param_1[0xd] % uVar3);
  local_c = (local_18 + local_24) * (float)_DAT_004c7108;
  local_8 = (local_14 + local_20) * (float)_DAT_004c7108;
  local_4 = (local_10 + local_1c) * (float)_DAT_004c7108;
  local_3c = local_3c - (float)param_1[2];
  local_38 = local_38 - (float)param_1[3];
  local_34 = local_34 - (float)param_1[4];
  uVar4 = __ftol();
  thunk_FUN_00466840(&local_3c,&local_3c,uVar4);
  fVar1 = local_c - local_3c;
  local_2c = local_8 - local_38;
  local_28 = local_4 - local_34;
  fVar2 = SQRT(fVar1 * fVar1 + local_2c * local_2c + local_28 * local_28);
  if (_DAT_004c7084 < fVar2) {
    fVar2 = _DAT_004c707c / fVar2;
    fVar1 = fVar1 * fVar2;
    local_2c = local_2c * fVar2;
    local_28 = local_28 * fVar2;
  }
  local_2c = local_2c * param_2;
  local_28 = local_28 * param_2;
  local_3c = fVar1 * param_2 + local_3c;
  if ((((local_24 <= local_3c) && (local_3c <= local_18)) && (local_20 <= local_2c + local_38)) &&
     (((local_2c + local_38 <= local_14 && (local_1c <= local_28 + local_34)) &&
      (local_28 + local_34 <= local_10)))) {
    return 1;
  }
  local_38 = DAT_00578d28 + _DAT_004c70e0;
  local_3c = DAT_00578d24;
  local_34 = DAT_00578d2c;
  uVar3 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
  thunk_FUN_0043c540(*param_1,&local_24,&local_18,param_1[0xc],(uint)param_1[0xd] % uVar3);
  local_c = (local_18 + local_24) * (float)_DAT_004c7108;
  local_8 = (local_14 + local_20) * (float)_DAT_004c7108;
  local_4 = (local_10 + local_1c) * (float)_DAT_004c7108;
  local_3c = local_3c - (float)param_1[2];
  local_38 = local_38 - (float)param_1[3];
  local_34 = local_34 - (float)param_1[4];
  uVar4 = __ftol();
  thunk_FUN_00466840(&local_3c,&local_3c,uVar4);
  local_c = local_c - local_3c;
  local_2c = local_8 - local_38;
  local_28 = local_4 - local_34;
  fVar1 = SQRT(local_c * local_c + local_2c * local_2c + local_28 * local_28);
  if (_DAT_004c7084 < fVar1) {
    fVar1 = _DAT_004c707c / fVar1;
    local_c = fVar1 * local_c;
    local_2c = local_2c * fVar1;
    local_28 = local_28 * fVar1;
  }
  local_3c = local_c * param_2 + local_3c;
  local_38 = local_2c * param_2 + local_38;
  local_34 = local_28 * param_2 + local_34;
  if (((local_24 <= local_3c) && (local_3c <= local_18)) &&
     ((local_20 <= local_38 &&
      (((local_38 <= local_14 && (local_1c <= local_34)) && (local_34 <= local_10)))))) {
    return 1;
  }
  return 0;
}


