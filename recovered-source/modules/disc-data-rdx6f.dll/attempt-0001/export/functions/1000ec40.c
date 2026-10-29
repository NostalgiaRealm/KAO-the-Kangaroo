/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000ec40 FUN_1000ec40
 * Signature and identifiers may be inferred. Body: 1000ec40-1000ec61
 * Decompiler message: 
 */

void __cdecl FUN_1000ec40(uint param_1)

{
  LeaveCriticalSection
            ((LPCRITICAL_SECTION)
             ((&DAT_100e0520)[(int)param_1 >> 5] + 0xc + (param_1 & 0x1f) * 0x24));
  return;
}

