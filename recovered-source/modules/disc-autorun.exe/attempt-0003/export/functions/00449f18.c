/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00449f18 FUN_00449f18
 * Signature and identifiers may be inferred. Body: 00449f18-00449f90
 * Decompiler message: 
 */

void FUN_00449f18(int param_1,uint *param_2)

{
  LPCSTR lpString;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar1;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  uint *local_8;
  
  puStack_14 = &stack0xfffffffc;
  local_8 = (uint *)0x0;
  puStack_18 = &LAB_00449f91;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  uVar1 = *(char *)(param_1 + 0x94) == '\0';
  if ((bool)uVar1) {
    FUN_00403b3c((int *)(param_1 + 0x7c),param_2);
  }
  else {
    puStack_14 = &stack0xfffffffc;
    FUN_00449ed0(param_1,(int *)&local_8);
    FUN_00403e78(local_8,param_2);
    if ((!(bool)uVar1) || (*(int *)(param_1 + 0x7c) != 0)) {
      lpString = FUN_00403f2c((undefined *)param_2);
      SetWindowTextA(*(HWND *)(param_1 + 0x24),lpString);
      FUN_00403ae8((int *)(param_1 + 0x7c));
    }
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00449f98;
  puStack_18 = (undefined1 *)0x449f90;
  FUN_00403ae8((int *)&local_8);
  return;
}

