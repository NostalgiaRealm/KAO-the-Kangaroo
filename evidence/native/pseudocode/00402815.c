// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402815

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0041c1b0(undefined4 *param_1,float param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = thunk_FUN_00407b50(param_1,0x42a00000);
  if ((((iVar1 != 0) && (*(char *)(param_1 + 0x18) == ' ')) && (param_1[0x8a] == 2)) &&
     ((uint)param_1[0xd] < 0x3e)) {
    if (((param_2 <= (float)_DAT_004c7330) || ((float)_DAT_004c7320 <= param_2)) &&
       (iVar1 = thunk_FUN_00407b50(param_1,0x41400000), iVar1 == 0)) {
      return;
    }
    param_1[0x8a] = 4;
    param_1[0xc] = param_1[0x25];
    param_1[0x16] = 0;
    param_1[0xd] = 0;
    uVar2 = thunk_FUN_0043c500(*param_1,param_1[0x25]);
    param_1[0xe] = uVar2;
    DAT_00523860 = DAT_00523860 + 1;
    uVar2 = thunk_FUN_0049e5c0(s_engine_punch_004cf258,1,0,0x44000000,0x44800000,0,0);
    thunk_FUN_0049e620(uVar2);
    if (DAT_00523860 == DAT_004cf1a0) {
      if (param_1[0x28] == -1) {
        thunk_FUN_0044cd20(&DAT_004cf254);
        DAT_005238ac = 1;
        return;
      }
      thunk_FUN_004083b0(param_1,7,0);
      *(undefined1 *)(param_1 + 0x18) = 0x48;
    }
    DAT_005238ac = 1;
  }
  return;
}


