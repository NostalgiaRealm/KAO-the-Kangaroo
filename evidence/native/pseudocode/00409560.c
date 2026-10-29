// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00409560

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00409560(int param_1,undefined4 *param_2)

{
  uint uVar1;
  undefined2 extraout_var;
  float local_8c;
  float local_88;
  float local_84;
  float local_80;
  float local_7c;
  float local_78;
  float local_74;
  float local_70;
  float local_6c;
  float local_68;
  float local_64;
  float local_60;
  float local_5c;
  float local_58;
  float local_54;
  
  uVar1 = thunk_FUN_0043c500(*param_2,param_2[0xc]);
  thunk_FUN_0043c540(*param_2,&local_74,&local_80,param_2[0xc],(uint)param_2[0xd] % uVar1);
  local_8c = (local_80 + local_74) * _DAT_004c714c;
  local_88 = (local_7c + local_70) * _DAT_004c714c;
  local_84 = (local_78 + local_6c) * _DAT_004c714c;
  thunk_FUN_00466840(&local_8c,&local_8c,
                     CONCAT22(extraout_var,*(short *)(param_2 + 6) + 0x1000) << 3);
  local_8c = local_8c + (float)param_2[2];
  local_88 = local_88 + (float)param_2[3];
  local_84 = local_84 + (float)param_2[4];
  param_2[0x7b] = local_8c;
  param_2[0x7c] = local_88;
  param_2[0x7d] = local_84;
  if (param_1 == 4) {
    local_5c = local_8c;
    local_58 = local_88;
    local_54 = local_84;
    thunk_FUN_004764e0(4,&local_68,0,1);
    return;
  }
  local_68 = local_8c;
  local_64 = local_88;
  local_60 = local_84;
  if (param_1 == 7) {
    thunk_FUN_004764e0(7,&local_68,0,1);
    return;
  }
  if (param_1 == 8) {
    thunk_FUN_004764e0(8,&local_68,0,1);
  }
  return;
}


