/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c350 reviewed_launcher_0042c350
 * Signature and identifiers may be inferred. Body: 0042c350-0042c36a
 * Decompiler message: 
 */

void reviewed_launcher_0042c350(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x4f)) {
    *(char *)(param_1 + 0x4f) = param_2;
    *(undefined1 *)(param_1 + 0x50) = 0;
    FUN_0042d260(param_1,0xb03c,0,0);
  }
  return;
}

