/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10008c68 FUN_10008c68
 * Signature and identifiers may be inferred. Body: 10008c68-10008cef
 * Decompiler message: 
 */

bool __cdecl FUN_10008c68(LPCSTR param_1)

{
  bool bVar1;
  
  DAT_10017ca8 = CreateFileA(param_1,0x80000000,3,(LPSECURITY_ATTRIBUTES)0x0,3,0x80,(HANDLE)0x0);
  bVar1 = DAT_10017ca8 != (HANDLE)0xffffffff;
  if (bVar1) {
    DAT_10017e14 = 0x800;
    DAT_10017cb8 = VirtualAlloc((LPVOID)0x0,0x800,0x3000,4);
    DAT_10017f18 = VirtualAlloc((LPVOID)0x0,DAT_10017e14,0x3000,4);
  }
  return bVar1;
}

