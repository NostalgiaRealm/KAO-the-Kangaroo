/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041e728 FUN_0041e728
 * Signature and identifiers may be inferred. Body: 0041e728-0041e7e6
 * Decompiler message: 
 */

void FUN_0041e728(byte param_1,undefined4 param_2,undefined *param_3)

{
  LPCSTR lpProcName;
  FARPROC pFVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined *local_8;
  
  puStack_18 = (undefined1 *)0x41e73e;
  local_8 = param_3;
  FUN_00403f1c((int)param_3);
  puStack_1c = &LAB_0041e7e7;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if ((&DAT_0047d6e4)[param_1] == '\0') {
    if (DAT_0047d6e0 == (HMODULE)0x0) {
      pFVar1 = (FARPROC)0x0;
    }
    else {
      puStack_18 = &stack0xfffffffc;
      if (((param_1 == 0) && (puStack_18 = &stack0xfffffffc, DAT_0047d6ec == '\0')) &&
         (puStack_18 = &stack0xfffffffc,
         DAT_0047d6d4 = FUN_0041e728(4,DAT_0047d6d4,"GetMonitorInfoA"), DAT_0047d6ec == '\0')) {
        FUN_00403ae8((int *)&local_8);
      }
      lpProcName = FUN_00403f2c(local_8);
      pFVar1 = GetProcAddress(DAT_0047d6e0,lpProcName);
    }
    if ((pFVar1 != (FARPROC)0x0) && (param_1 != 0)) {
      DAT_0047d6ec = '\x01';
    }
    (&DAT_0047d6e4)[param_1] = 1;
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0041e7ee;
  puStack_1c = (undefined1 *)0x41e7e6;
  FUN_00403ae8((int *)&local_8);
  return;
}

