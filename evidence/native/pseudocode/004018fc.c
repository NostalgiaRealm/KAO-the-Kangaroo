// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004018fc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004200c0(undefined4 *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  
  iVar1 = param_1[0x93];
  param_1[0x93] = iVar1 + 1;
  if ((float)param_1[0x98] < (float)param_1[3]) {
    param_1[3] = (float)param_1[3] - (float)(iVar1 + 1) * (float)_DAT_004c7550;
    return;
  }
  param_1[0x93] = 0;
  param_1[0xc] = param_1[0x24];
  param_1[0x8a] = 3;
  uVar2 = thunk_FUN_0043c500(*param_1,param_1[0x24]);
  param_1[0xe] = uVar2;
  param_1[0xd] = 0;
  *(undefined1 *)(param_1 + 0x18) = 0x28;
  uStack_68 = param_1[2];
  uStack_34 = 0x19;
  uStack_64 = param_1[3];
  uStack_60 = param_1[4];
  uStack_30 = 0x80;
  uStack_2c = 0x200;
  uStack_28 = 8;
  uStack_38 = 0x3f000000;
  thunk_FUN_004764e0(0x2e,&uStack_68,0,0);
  uVar2 = thunk_FUN_0049e5c0(s_charact_100tonz_004cf4f4,1,&uStack_68,0x45000000,0x457a0000,0,0);
  thunk_FUN_0049e620(uVar2);
  return;
}


