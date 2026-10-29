/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040192e thunk_FUN_00421560
 * Signature and identifiers may be inferred. Body: 0040192e-00401932
 * Decompiler message: 
 */

void __fastcall thunk_FUN_00421560(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 extraout_var;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  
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
    uStack_34 = 0x19;
    fStack_68 = *(float *)(param_3 + 8);
    uStack_30 = 0x80;
    fStack_64 = *(float *)(param_3 + 0xc);
    fStack_60 = *(float *)(param_3 + 0x10);
    uStack_2c = 0x200;
    uStack_28 = 8;
    uStack_38 = 0;
    thunk_FUN_004764e0(0x2e,&fStack_68,0,0);
    DAT_00523844 = 0x20;
    uVar2 = extraout_var;
  }
  if (DAT_00523848 == 0) {
    iVar1 = *(int *)(param_3 + 0x210);
    if (((iVar1 == 1) && (*(int *)(param_3 + 0x228) == 6)) && (*(int *)(param_3 + 0x34) == 0x20)) {
      fStack_74 = 45.0;
      fStack_70 = 0.0;
      fStack_6c = -208.0;
      thunk_FUN_00466840(&fStack_74,&fStack_74,
                         CONCAT22(uVar2,*(short *)(param_3 + 0x18) + 0x1000) << 3);
      fStack_68 = fStack_74 + *(float *)(param_3 + 8);
      uStack_34 = 8;
      uStack_30 = 0x14;
      uStack_2c = 400;
      fStack_64 = fStack_70 + *(float *)(param_3 + 0xc);
      uStack_28 = 1;
      fStack_60 = fStack_6c + *(float *)(param_3 + 0x10);
    }
    else if (((iVar1 == 6) && (*(int *)(param_3 + 0x228) == 4)) && (*(int *)(param_3 + 0x34) == 5))
    {
      fStack_74 = 0.0;
      fStack_70 = 0.0;
      fStack_6c = 128.0;
      thunk_FUN_00466840(&fStack_74,&fStack_74,
                         (uint)(ushort)(*(short *)(param_3 + 0x18) + 0x1000) << 3);
      fStack_68 = fStack_74 + *(float *)(param_3 + 8);
      uStack_34 = 0xf;
      uStack_30 = 0x80;
      uStack_2c = 0x200;
      fStack_64 = fStack_70 + *(float *)(param_3 + 0xc);
      uStack_28 = 8;
      fStack_60 = fStack_6c + *(float *)(param_3 + 0x10);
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
      fStack_74 = 0.0;
      fStack_70 = 0.0;
      fStack_6c = -128.0;
      thunk_FUN_00466840(&fStack_74,&fStack_74,
                         (uint)(ushort)(*(short *)(param_3 + 0x18) + 0x1000) << 3);
      fStack_68 = fStack_74 + *(float *)(param_3 + 8);
      uStack_34 = 0xf;
      uStack_30 = 0x80;
      uStack_2c = 0x200;
      fStack_64 = fStack_70 + *(float *)(param_3 + 0xc);
      uStack_28 = 8;
      fStack_60 = fStack_6c + *(float *)(param_3 + 0x10);
    }
    uStack_38 = 0;
    thunk_FUN_004764e0(0x2e,&fStack_68,0,0);
    DAT_00523848 = 0x20;
  }
  return;
}

