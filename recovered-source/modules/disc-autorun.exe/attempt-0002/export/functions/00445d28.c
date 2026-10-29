/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00445d28 FUN_00445d28
 * Signature and identifiers may be inferred. Body: 00445d28-00445d77
 * Decompiler message: 
 */

void FUN_00445d28(int param_1,undefined4 param_2)

{
  HANDLE pvVar1;
  
  if ((*(char *)(param_1 + 0x216) != '\0') && (*(int *)(param_1 + 0x208) != 0)) {
    FUN_0042d260(*(int *)(param_1 + 0x208),0xb004,0,param_2);
  }
  if (*(char *)(param_1 + 0x217) == '\x02') {
    pvVar1 = FUN_00444a54(param_1);
    if (pvVar1 != (HANDLE)0x0) {
      pvVar1 = FUN_00444a54(param_1);
      FUN_00445d28((int)pvVar1,param_2);
    }
  }
  return;
}

