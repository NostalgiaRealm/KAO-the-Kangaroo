/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00401a70 FUN_00401a70
 * Signature and identifiers may be inferred. Body: 00401a70-00401b25
 * Decompiler message: 
 */

void FUN_00401a70(void)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  InitializeCriticalSection((LPCRITICAL_SECTION)&DAT_0047d434);
  if (DAT_0047d045 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0047d434);
  }
  FUN_00401434(0x47d454);
  FUN_00401434(0x47d464);
  FUN_00401434(0x47d490);
  DAT_0047d48c = LocalAlloc(0,0xff8);
  if (DAT_0047d48c != (HLOCAL)0x0) {
    iVar1 = 3;
    do {
      *(undefined4 *)((int)DAT_0047d48c + iVar1 * 4 + -0xc) = 0;
      iVar1 = iVar1 + 1;
    } while (iVar1 != 0x401);
    DAT_0047d478 = &DAT_0047d474;
    DAT_0047d474 = &DAT_0047d474;
    DAT_0047d480 = &DAT_0047d474;
    DAT_0047d42c = 1;
  }
  *in_FS_OFFSET = uStack_10;
  if (DAT_0047d045 != '\0') {
    uStack_10 = 0x401b25;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0047d434);
  }
  return;
}

