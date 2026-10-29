// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00408000

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00408000(int param_1,int param_2,float param_3,float param_4)

{
  float fVar1;
  int iVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  uint uVar3;
  float local_68;
  float local_64;
  float local_60;
  float local_5c;
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  undefined1 local_38 [12];
  undefined1 local_2c [16];
  undefined1 local_1c [28];
  
  local_68 = DAT_00578d24;
  local_64 = DAT_00578d28 + param_4;
  local_60 = DAT_00578d2c;
  uVar3 = 0;
  local_5c = *(float *)(param_1 + 8);
  local_58 = *(float *)(param_1 + 0xc) + param_4;
  local_54 = *(float *)(param_1 + 0x10);
  if (param_4 < _DAT_004c7120) {
    thunk_FUN_00444d60(&local_68,local_1c,1,0);
  }
  iVar2 = thunk_FUN_00422060(local_2c,local_38,&local_68,&local_5c,1);
  if (iVar2 == 0) {
    if (param_2 != 0) {
      return 0;
    }
    uVar3 = 1;
  }
  local_50 = 0.0;
  local_4c = 0.0;
  local_48 = 0.0;
  thunk_FUN_00466840(&local_50,&local_50,CONCAT22(extraout_var,DAT_00578d1c._2_2_));
  fVar1 = _DAT_004c7084;
  local_68 = local_50 + local_68;
  local_64 = local_4c + local_64;
  local_60 = local_60 + local_48;
  local_44 = param_3 * _DAT_004c711c;
  local_40 = _DAT_004c7084;
  local_3c = _DAT_004c7084;
  thunk_FUN_00466840(&local_44,&local_44,
                     CONCAT22(extraout_var_00,*(short *)(param_1 + 0x18) + 0x1000) << 3);
  local_5c = local_44 + local_5c;
  local_58 = local_40 + local_58;
  local_54 = local_54 + local_3c;
  iVar2 = thunk_FUN_00422060(local_2c,local_38,&local_68,&local_5c,1);
  local_68 = local_68 - local_50;
  local_64 = local_64 - local_4c;
  local_60 = local_60 - local_48;
  local_5c = local_5c - local_44;
  local_58 = local_58 - local_40;
  local_54 = local_54 - local_3c;
  if (iVar2 == 0) {
    if (param_2 != 0) {
      return 0;
    }
    uVar3 = uVar3 | 2;
  }
  local_50 = 0.0;
  local_4c = 0.0;
  local_48 = 0.0;
  thunk_FUN_00466840(&local_50,&local_50,CONCAT22(extraout_var_02,DAT_00578d1c._2_2_));
  local_68 = local_50 + local_68;
  local_40 = fVar1;
  local_3c = fVar1;
  local_64 = local_4c + local_64;
  local_60 = local_60 + local_48;
  local_44 = param_3 * _DAT_004c7118;
  thunk_FUN_00466840(&local_44,&local_44,
                     CONCAT22(extraout_var_01,*(short *)(param_1 + 0x18) + 0x1000) << 3);
  local_5c = local_44 + local_5c;
  local_58 = local_40 + local_58;
  local_54 = local_54 + local_3c;
  iVar2 = thunk_FUN_00422060(local_2c,local_38,&local_68,&local_5c,1);
  if (iVar2 == 0) {
    uVar3 = uVar3 | 4;
    if (param_2 != 0) {
      return 0;
    }
  }
  else if (param_2 != 0) {
    return 1;
  }
  return uVar3;
}


