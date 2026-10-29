/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10007d69 FUN_10007d69
 * Signature and identifiers may be inferred. Body: 10007d69-10007dbd
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10007d69(int param_1)

{
  int iVar1;
  int local_8;
  
  local_8 = 0;
  while( true ) {
    if (0x31 < local_8) {
      return 1;
    }
    iVar1 = FUN_10007cab(local_8 + param_1);
    if (iVar1 == 0) break;
    FUN_10007bcf();
    local_8 = local_8 + 10;
  }
  return 0;
}

