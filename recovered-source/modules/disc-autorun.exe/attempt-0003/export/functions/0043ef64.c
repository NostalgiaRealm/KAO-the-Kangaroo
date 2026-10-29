/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043ef64 FUN_0043ef64
 * Signature and identifiers may be inferred. Body: 0043ef64-0043efaa
 * Decompiler message: 
 */

void FUN_0043ef64(int *param_1)

{
  HANDLE pvVar1;
  
  if ((PTR_DAT_0047cde8[9] != '\0') && (*(char *)((int)param_1 + 0x35) != '\0')) {
    pvVar1 = FUN_0043a15c((POINT *)(param_1 + 0x12));
    if (pvVar1 == (HANDLE)0x0) {
      FUN_0043e728(param_1,*(char *)(*(int *)PTR_DAT_0047cc8c + 0x28));
      *(undefined1 *)((int)param_1 + 0x35) = 1;
    }
    else {
      FUN_0043e728(param_1,*(char *)((int)pvVar1 + 0x4f));
      *(undefined1 *)((int)param_1 + 0x35) = 1;
    }
  }
  return;
}

