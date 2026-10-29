/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000bf85 FUN_1000bf85
 * Signature and identifiers may be inferred. Body: 1000bf85-1000bfb3
 * Decompiler message: 
 */

void __cdecl FUN_1000bf85(uint param_1)

{
  if ((0x10020cdf < param_1) && (param_1 < 0x10020f41)) {
    FUN_10009f7d(((int)(param_1 + 0xeffdf320) >> 5) + 0x1c);
    return;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x20));
  return;
}

