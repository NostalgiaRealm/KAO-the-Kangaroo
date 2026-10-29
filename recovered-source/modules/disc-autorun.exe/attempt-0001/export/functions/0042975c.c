/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042975c FUN_0042975c
 * Signature and identifiers may be inferred. Body: 0042975c-00429783
 * Decompiler message: 
 */

HANDLE FUN_0042975c(void)

{
  HWND pHVar1;
  HANDLE pvVar2;
  
  pHVar1 = GetCapture();
  pvVar2 = FUN_004294d4(pHVar1);
  if (((pvVar2 != (HANDLE)0x0) && (DAT_0047b7a4 != (HANDLE)0x0)) &&
     (pvVar2 == *(HANDLE *)((int)DAT_0047b7a4 + 0x24))) {
    pvVar2 = DAT_0047b7a4;
  }
  return pvVar2;
}

