/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c076 FUN_1000c076
 * Signature and identifiers may be inferred. Body: 1000c076-1000c098
 * Decompiler message: 
 */

void __cdecl FUN_1000c076(int param_1,int param_2)

{
  if (param_1 < 0x14) {
    FUN_1000a04e(param_1 + 0x1c);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_2 + 0x20));
  return;
}

