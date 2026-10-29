/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100066d1 FUN_100066d1
 * Signature and identifiers may be inferred. Body: 100066d1-100066f9
 * Decompiler message: 
 */

byte __cdecl FUN_100066d1(uint param_1)

{
  if (DAT_1000ac20 <= param_1) {
    return 0;
  }
  return *(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 0x40;
}

