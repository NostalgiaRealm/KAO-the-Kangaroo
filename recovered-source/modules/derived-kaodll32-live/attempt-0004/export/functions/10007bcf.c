/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10007bcf FUN_10007bcf
 * Signature and identifiers may be inferred. Body: 10007bcf-10007caa
 * Decompiler message: 
 */

undefined4 FUN_10007bcf(void)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int local_10;
  int local_c;
  
  local_c = 0;
  while( true ) {
    if (1 < local_c) {
      return 1;
    }
    FUN_100064e9();
    FUN_100072e5();
    FUN_100064e9();
    iVar2 = FUN_10007b18();
    if (iVar2 == 0) break;
    FUN_100064e9();
    uVar3 = FUN_100071e4();
    if ((uVar3 & 0xffff) != 0) {
      if (local_c != 0) {
        FUN_10006f73();
      }
      FUN_1000728f();
    }
    FUN_100064e9();
    local_10 = 0x10;
    while ((local_10 < 0x1e && (sVar1 = FUN_100073c2(), sVar1 == 0))) {
      local_10 = local_10 + 1;
    }
    if (local_10 == 0x1d) {
      return 0;
    }
    local_c = local_c + 1;
  }
  return 0;
}

