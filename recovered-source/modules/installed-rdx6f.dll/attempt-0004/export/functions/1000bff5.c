/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bff5 FUN_1000bff5
 * Signature and identifiers may be inferred. Body: 1000bff5-1000c023
 * Decompiler message: 
 */

void __cdecl FUN_1000bff5(uint param_1)

{
  if ((0x10020cdf < param_1) && (param_1 < 0x10020f41)) {
    FUN_10009fed(((int)(param_1 + 0xeffdf320) >> 5) + 0x1c);
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x20));
  return;
}

