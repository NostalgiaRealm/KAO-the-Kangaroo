/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c218 reviewed_launcher_0042c218
 * Signature and identifiers may be inferred. Body: 0042c218-0042c22e
 * Decompiler message: 
 */

void reviewed_launcher_0042c218(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x48)) {
    *(char *)(param_1 + 0x48) = param_2;
    FUN_0042d260(param_1,0xb00c,0,0);
  }
  return;
}

