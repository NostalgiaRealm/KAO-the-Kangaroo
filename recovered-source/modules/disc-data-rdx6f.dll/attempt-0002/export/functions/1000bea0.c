/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000bea0 FUN_1000bea0
 * Signature and identifiers may be inferred. Body: 1000bea0-1000bec8
 * Decompiler message: 
 */

byte __cdecl FUN_1000bea0(uint param_1)

{
  if (DAT_100e065c <= param_1) {
    return 0;
  }
  return *(byte *)((&DAT_100e0520)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 0x40;
}

