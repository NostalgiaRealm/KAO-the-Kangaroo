/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bf10 FUN_1000bf10
 * Signature and identifiers may be inferred. Body: 1000bf10-1000bf38
 * Decompiler message: 
 */

byte __cdecl FUN_1000bf10(uint param_1)

{
  if (DAT_100e063c <= param_1) {
    return 0;
  }
  return *(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 0x40;
}

