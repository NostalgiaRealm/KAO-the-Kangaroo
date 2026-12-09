/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040b868 FUN_0040b868
 * Signature and identifiers may be inferred. Body: 0040b868-0040b8bc
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0040b868(void)

{
  BOOL BVar1;
  _OSVERSIONINFOA local_94;
  
  local_94.dwOSVersionInfoSize = 0x94;
  BVar1 = GetVersionExA(&local_94);
  if (BVar1 != 0) {
    DAT_0047b0c4 = local_94.dwPlatformId;
    DAT_0047b0c8 = local_94.dwMajorVersion;
    DAT_0047b0cc = local_94.dwMinorVersion;
    _DAT_0047b0d0 = local_94.dwBuildNumber;
    FUN_00403d18((int *)&DAT_0047b0d4,local_94.szCSDVersion,0x80);
  }
  return;
}

