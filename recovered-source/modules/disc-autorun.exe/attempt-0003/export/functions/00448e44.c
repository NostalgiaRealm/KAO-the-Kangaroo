/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00448e44 FUN_00448e44
 * Signature and identifiers may be inferred. Body: 00448e44-00448e9f
 * Decompiler message: 
 */

void FUN_00448e44(void)

{
  DWORD DVar1;
  
  if (DAT_0047d7ec != (HHOOK)0x0) {
    UnhookWindowsHookEx(DAT_0047d7ec);
  }
  DAT_0047d7ec = (HHOOK)0x0;
  if (DAT_0047d7f0 != (HANDLE)0x0) {
    SetEvent(DAT_0047d7e8);
    DVar1 = GetCurrentThreadId();
    if (DVar1 != DAT_0047d7e4) {
      WaitForSingleObject(DAT_0047d7f0,0xffffffff);
    }
    CloseHandle(DAT_0047d7f0);
    DAT_0047d7f0 = (HANDLE)0x0;
  }
  return;
}

