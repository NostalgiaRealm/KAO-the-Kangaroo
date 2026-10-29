/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000bfd7 FUN_1000bfd7
 * Signature and identifiers may be inferred. Body: 1000bfd7-1000c005
 * Decompiler message: 
 */

void __cdecl FUN_1000bfd7(uint param_1)

{
  if ((0x10020cdf < param_1) && (param_1 < 0x10020f41)) {
    FUN_10009fde(((int)(param_1 + 0xeffdf320) >> 5) + 0x1c);
    return;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x20));
  return;
}

