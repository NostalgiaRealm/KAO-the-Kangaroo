/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10008a75 FUN_10008a75
 * Signature and identifiers may be inferred. Body: 10008a75-10008ab4
 * Decompiler message: 
 */

bool __cdecl FUN_10008a75(int param_1)

{
  DWORD DVar1;
  
  DVar1 = SetFilePointer(DAT_10017ca8,param_1 * DAT_10017e14,(PLONG)0x0,0);
  return DVar1 != 0xffffffff;
}

