// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040302b

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0041d240(undefined4 *param_1,float param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = thunk_FUN_00407b50(param_1,0x42a00000);
  if ((iVar1 != 0) && (1 < (int)param_1[0x96])) {
    if (((param_2 <= (float)_DAT_004c7330) || ((float)_DAT_004c7320 <= param_2)) &&
       (iVar1 = thunk_FUN_00407b50(param_1,0x41400000), iVar1 == 0)) {
      return;
    }
    thunk_FUN_00409560(4,param_1);
    thunk_FUN_00409560(7,param_1);
    param_1[0x8a] = 4;
    param_1[0xc] = param_1[0x25];
    *(undefined1 *)(param_1 + 0x18) = 0x23;
    param_1[0x16] = 0;
    param_1[0xd] = 0;
    uVar2 = thunk_FUN_0043c500(*param_1,param_1[0x25]);
    param_1[0xe] = uVar2;
    DAT_00523860 = DAT_00523860 + 1;
    if (DAT_00523860 == DAT_004cf1a0) {
      if (param_1[0x28] == -1) {
        thunk_FUN_0044cd20(&DAT_004cf254);
      }
      else {
        thunk_FUN_004083b0(param_1,7,0);
        *(undefined1 *)(param_1 + 0x18) = 0x48;
        param_1[0x46] = 0;
      }
    }
    DAT_005238ac = 1;
    if (DAT_00523860 != DAT_004cf1a0) {
      if ((DAT_004d2d48 != 1) && (DAT_004d2d48 != 2)) {
        if (DAT_004d2d48 == 4) {
          param_1[0x46] = 0x19;
          return;
        }
        param_1[0x46] = 100;
        return;
      }
      param_1[0x46] = 0x14;
    }
  }
  return;
}


