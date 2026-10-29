/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00417f44 FUN_00417f44
 * Signature and identifiers may be inferred. Body: 00417f44-00417f99
 * Decompiler message: 
 */

void FUN_00417f44(int param_1)

{
  if ((*(HDC *)(param_1 + 4) != (HDC)0x0) &&
     (*(byte *)(param_1 + 8) != (*(byte *)(param_1 + 8) & 0xf1))) {
    SelectObject(*(HDC *)(param_1 + 4),DAT_0047d658);
    SelectObject(*(HDC *)(param_1 + 4),DAT_0047d65c);
    SelectObject(*(HDC *)(param_1 + 4),DAT_0047d660);
    *(byte *)(param_1 + 8) = *(byte *)(param_1 + 8) & 0xf1;
  }
  return;
}

