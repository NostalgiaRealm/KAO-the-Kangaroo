/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000a47f FUN_1000a47f
 * Signature and identifiers may be inferred. Body: 1000a47f-1000a4b5
 * Decompiler message: 
 */

bool __cdecl FUN_1000a47f(LPVOID param_1,SIZE_T param_2)

{
  BOOL BVar1;
  
  BVar1 = VirtualFree(param_1,param_2,0x4000);
  return BVar1 != 0;
}

