/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000a442 FUN_1000a442
 * Signature and identifiers may be inferred. Body: 1000a442-1000a47e
 * Decompiler message: 
 */

LPVOID __cdecl FUN_1000a442(SIZE_T param_1)

{
  LPVOID pvVar1;
  
  pvVar1 = VirtualAlloc((LPVOID)0x0,param_1,0x1000,4);
  if (pvVar1 == (LPVOID)0x0) {
    pvVar1 = (LPVOID)0x0;
  }
  return pvVar1;
}

