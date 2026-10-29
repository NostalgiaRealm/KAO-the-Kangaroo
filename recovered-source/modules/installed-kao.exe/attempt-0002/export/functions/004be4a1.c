/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004be4a1 FUN_004be4a1
 * Signature and identifiers may be inferred. Body: 004be4a1-004be4dd
 * Decompiler message: 
 */

undefined4 FUN_004be4a1(uint param_1)

{
  if ((param_1 < DAT_006495dc) &&
     ((*(byte *)((&DAT_006494a0)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 8) & 1) != 0)) {
    return *(undefined4 *)((&DAT_006494a0)[(int)param_1 >> 5] + (param_1 & 0x1f) * 8);
  }
  DAT_00647bc0 = 0;
  DAT_00647bbc = 9;
  return 0xffffffff;
}

