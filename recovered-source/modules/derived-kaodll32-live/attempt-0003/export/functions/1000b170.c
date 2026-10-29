/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000b170 FUN_1000b170
 * Signature and identifiers may be inferred. Body: 1000b170-1000b19f
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000b170(LPCSTR param_1)

{
  BOOL BVar1;
  uint uVar2;
  
  BVar1 = DeleteFileA(param_1);
  uVar2 = 0;
  if (BVar1 == 0) {
    uVar2 = GetLastError();
  }
  if (uVar2 != 0) {
    FUN_1000cc50(uVar2);
    return 0xffffffff;
  }
  return 0;
}

