/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00401b34 FUN_00401b34
 * Signature and identifiers may be inferred. Body: 00401b34-00401c09;00401c11-00401c13
 * Decompiler message: 
 */

void FUN_00401b34(void)

{
  undefined4 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  
  if (DAT_0047d42c == '\0') {
    return;
  }
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  if (DAT_0047d045 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0047d434);
  }
  DAT_0047d42c = 0;
  LocalFree(DAT_0047d48c);
  DAT_0047d48c = (HLOCAL)0x0;
  for (puVar1 = DAT_0047d454; (undefined4 **)puVar1 != &DAT_0047d454; puVar1 = (undefined4 *)*puVar1
      ) {
    VirtualFree((LPVOID)puVar1[2],0,0x8000);
  }
  FUN_00401434(0x47d454);
  FUN_00401434(0x47d464);
  FUN_00401434(0x47d490);
  puVar1 = DAT_0047d44c;
  while (puVar1 != (undefined4 *)0x0) {
    DAT_0047d44c = (undefined4 *)*puVar1;
    LocalFree(puVar1);
    puVar1 = DAT_0047d44c;
  }
  DAT_0047d44c = puVar1;
  *in_FS_OFFSET = uStack_14;
  if (DAT_0047d045 != '\0') {
    uStack_14 = 0x401bff;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0047d434);
  }
  uStack_14 = 0x401c09;
  DeleteCriticalSection((LPCRITICAL_SECTION)&DAT_0047d434);
  return;
}

