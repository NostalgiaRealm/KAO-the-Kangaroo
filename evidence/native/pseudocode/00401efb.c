// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401efb

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00409560(int param_1,undefined4 *param_2)

{
  uint uVar1;
  undefined2 extraout_var;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  
  uVar1 = thunk_FUN_0043c500(*param_2,param_2[0xc]);
  thunk_FUN_0043c540(*param_2,&fStack_74,&fStack_80,param_2[0xc],(uint)param_2[0xd] % uVar1);
  fStack_8c = (fStack_80 + fStack_74) * _DAT_004c714c;
  fStack_88 = (fStack_7c + fStack_70) * _DAT_004c714c;
  fStack_84 = (fStack_78 + fStack_6c) * _DAT_004c714c;
  thunk_FUN_00466840(&fStack_8c,&fStack_8c,
                     CONCAT22(extraout_var,*(short *)(param_2 + 6) + 0x1000) << 3);
  fStack_8c = fStack_8c + (float)param_2[2];
  fStack_88 = fStack_88 + (float)param_2[3];
  fStack_84 = fStack_84 + (float)param_2[4];
  param_2[0x7b] = fStack_8c;
  param_2[0x7c] = fStack_88;
  param_2[0x7d] = fStack_84;
  if (param_1 == 4) {
    fStack_5c = fStack_8c;
    fStack_58 = fStack_88;
    fStack_54 = fStack_84;
    thunk_FUN_004764e0(4,&fStack_68,0,1);
    return;
  }
  fStack_68 = fStack_8c;
  fStack_64 = fStack_88;
  fStack_60 = fStack_84;
  if (param_1 == 7) {
    thunk_FUN_004764e0(7,&fStack_68,0,1);
    return;
  }
  if (param_1 == 8) {
    thunk_FUN_004764e0(8,&fStack_68,0,1);
  }
  return;
}


