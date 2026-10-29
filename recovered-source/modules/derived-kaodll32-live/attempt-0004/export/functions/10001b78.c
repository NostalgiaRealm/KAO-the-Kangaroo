/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10001b78 FUN_10001b78
 * Signature and identifiers may be inferred. Body: 10001b78-10001bb4
 * Decompiler message: 
 */

LPVOID __cdecl FUN_10001b78(SIZE_T param_1)

{
  LPVOID pvVar1;
  
  pvVar1 = VirtualAlloc((LPVOID)0x0,param_1,0x1000,4);
  if (pvVar1 == (LPVOID)0x0) {
    pvVar1 = (LPVOID)0x0;
  }
  return pvVar1;
}

