/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10001bed FUN_10001bed
 * Signature and identifiers may be inferred. Body: 10001bed-10001c23
 * Decompiler message: 
 */

bool __cdecl FUN_10001bed(LPVOID param_1,SIZE_T param_2)

{
  BOOL BVar1;
  
  BVar1 = VirtualFree(param_1,param_2,0x4000);
  return BVar1 != 0;
}

