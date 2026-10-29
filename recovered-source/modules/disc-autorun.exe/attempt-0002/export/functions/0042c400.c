/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c400 FUN_0042c400
 * Signature and identifiers may be inferred. Body: 0042c400-0042c423
 * Decompiler message: 
 */

void FUN_0042c400(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x89)) {
    *(char *)(param_1 + 0x89) = param_2;
    *(undefined1 *)(param_1 + 0x8a) = 0;
    FUN_0042d260(param_1,0xb022,0,0);
  }
  return;
}

