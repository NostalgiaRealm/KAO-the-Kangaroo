/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004be011 FUN_004be011
 * Signature and identifiers may be inferred. Body: 004be011-004be036
 * Decompiler message: 
 */

byte FUN_004be011(uint param_1)

{
  if (DAT_006495dc <= param_1) {
    return 0;
  }
  return *(byte *)((&DAT_006494a0)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 8) & 0x40;
}

