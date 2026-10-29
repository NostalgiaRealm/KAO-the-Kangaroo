/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043e74c FUN_0043e74c
 * Signature and identifiers may be inferred. Body: 0043e74c-0043e770
 * Decompiler message: 
 */

void FUN_0043e74c(int *param_1)

{
  HANDLE pvVar1;
  
  if (*(char *)((int)param_1 + 0x35) != '\0') {
    pvVar1 = FUN_004294d4((HWND)param_1[0xb]);
    if (pvVar1 != (HANDLE)0x0) {
      FUN_0043e728(param_1,*(char *)((int)pvVar1 + 0x4f));
      *(undefined1 *)((int)param_1 + 0x35) = 1;
    }
  }
  return;
}

