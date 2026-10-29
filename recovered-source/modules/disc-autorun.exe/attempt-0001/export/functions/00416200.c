/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00416200 FUN_00416200
 * Signature and identifiers may be inferred. Body: 00416200-00416212
 * Decompiler message: 
 */

void FUN_00416200(HGDIOBJ param_1)

{
  if ((param_1 != (HGDIOBJ)0x0) && (param_1 != DAT_0047d64c)) {
    DeleteObject(param_1);
  }
  return;
}

