/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040c204 FUN_0040c204
 * Signature and identifiers may be inferred. Body: 0040c204-0040c239
 * Decompiler message: 
 */

void FUN_0040c204(void)

{
  HMODULE hModule;
  
  hModule = GetModuleHandleA("kernel32.dll");
  if (hModule != (HMODULE)0x0) {
    DAT_0047b130 = GetProcAddress(hModule,"GetDiskFreeSpaceExA");
  }
  if (DAT_0047b130 == (FARPROC)0x0) {
    DAT_0047b130 = (FARPROC)&LAB_00408638;
  }
  return;
}

