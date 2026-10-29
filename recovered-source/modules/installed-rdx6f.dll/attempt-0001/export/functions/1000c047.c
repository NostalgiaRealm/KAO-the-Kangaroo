/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c047 FUN_1000c047
 * Signature and identifiers may be inferred. Body: 1000c047-1000c075
 * Decompiler message: 
 */

void __cdecl FUN_1000c047(uint param_1)

{
  if ((0x10020cdf < param_1) && (param_1 < 0x10020f41)) {
    FUN_1000a04e(((int)(param_1 + 0xeffdf320) >> 5) + 0x1c);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x20));
  return;
}

