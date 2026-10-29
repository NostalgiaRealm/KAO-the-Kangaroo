/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401df2 thunk_FUN_00491640
 * Signature and identifiers may be inferred. Body: 00401df2-00401df6
 * Decompiler message: 
 */

void thunk_FUN_00491640(int param_1)

{
  if (((&DAT_0057fe78)[param_1 * 0x23] != 0) &&
     (((&DAT_0057fe88)[param_1 * 0x23] & DAT_004d2d48) == DAT_004d2d48)) {
    thunk_FUN_004790a0(&DAT_0058d5a8 + (&DAT_0057fe7c)[param_1 * 0x23] * 0x38,1);
  }
  (&DAT_0057fe78)[param_1 * 0x23] = 0;
  return;
}

