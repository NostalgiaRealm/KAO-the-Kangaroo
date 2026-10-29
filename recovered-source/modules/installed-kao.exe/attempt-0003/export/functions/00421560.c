/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00421560 FUN_00421560
 * Signature and identifiers may be inferred. Body: 00421560-00421831
 * Decompiler message: 
 */

void __fastcall FUN_00421560(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 extraout_var;
  float local_74;
  float local_70;
  float local_6c;
  float local_68;
  float local_64;
  float local_60;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  
  uVar2 = (undefined2)((uint)param_2 >> 0x10);
  if (DAT_00523844 != 0) {
    DAT_00523844 = DAT_00523844 + -1;
  }
  if (DAT_00523848 != 0) {
    DAT_00523848 = DAT_00523848 + -1;
  }
  if (DAT_0052384c != 0) {
    DAT_0052384c = DAT_0052384c + -1;
  }
  if ((((DAT_00523844 == 0) && (*(int *)(param_3 + 0x210) == 1)) && (*(int *)(param_3 + 0x228) == 4)
      ) && (*(int *)(param_3 + 0x34) == 10)) {
    local_34 = 0x19;
    local_68 = *(float *)(param_3 + 8);
    local_30 = 0x80;
    local_64 = *(float *)(param_3 + 0xc);
    local_60 = *(float *)(param_3 + 0x10);
    local_2c = 0x200;
    local_28 = 8;
    local_38 = 0;
    thunk_FUN_004764e0(0x2e,&local_68,0,0);
    DAT_00523844 = 0x20;
    uVar2 = extraout_var;
  }
  if (DAT_00523848 == 0) {
    iVar1 = *(int *)(param_3 + 0x210);
    if (((iVar1 == 1) && (*(int *)(param_3 + 0x228) == 6)) && (*(int *)(param_3 + 0x34) == 0x20)) {
      local_74 = 45.0;
      local_70 = 0.0;
      local_6c = -208.0;
      thunk_FUN_00466840(&local_74,&local_74,
                         CONCAT22(uVar2,*(short *)(param_3 + 0x18) + 0x1000) << 3);
      local_68 = local_74 + *(float *)(param_3 + 8);
      local_34 = 8;
      local_30 = 0x14;
      local_2c = 400;
      local_64 = local_70 + *(float *)(param_3 + 0xc);
      local_28 = 1;
      local_60 = local_6c + *(float *)(param_3 + 0x10);
    }
    else if (((iVar1 == 6) && (*(int *)(param_3 + 0x228) == 4)) && (*(int *)(param_3 + 0x34) == 5))
    {
      local_74 = 0.0;
      local_70 = 0.0;
      local_6c = 128.0;
      thunk_FUN_00466840(&local_74,&local_74,
                         (uint)(ushort)(*(short *)(param_3 + 0x18) + 0x1000) << 3);
      local_68 = local_74 + *(float *)(param_3 + 8);
      local_34 = 0xf;
      local_30 = 0x80;
      local_2c = 0x200;
      local_64 = local_70 + *(float *)(param_3 + 0xc);
      local_28 = 8;
      local_60 = local_6c + *(float *)(param_3 + 0x10);
    }
    else {
      if (iVar1 != 3) {
        return;
      }
      if (*(int *)(param_3 + 0x228) != 5) {
        return;
      }
      if (*(int *)(param_3 + 0x34) != 8) {
        return;
      }
      local_74 = 0.0;
      local_70 = 0.0;
      local_6c = -128.0;
      thunk_FUN_00466840(&local_74,&local_74,
                         (uint)(ushort)(*(short *)(param_3 + 0x18) + 0x1000) << 3);
      local_68 = local_74 + *(float *)(param_3 + 8);
      local_34 = 0xf;
      local_30 = 0x80;
      local_2c = 0x200;
      local_64 = local_70 + *(float *)(param_3 + 0xc);
      local_28 = 8;
      local_60 = local_6c + *(float *)(param_3 + 0x10);
    }
    local_38 = 0;
    thunk_FUN_004764e0(0x2e,&local_68,0,0);
    DAT_00523848 = 0x20;
  }
  return;
}

