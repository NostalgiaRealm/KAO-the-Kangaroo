/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c448 FUN_0042c448
 * Signature and identifiers may be inferred. Body: 0042c448-0042c462
 * Decompiler message: 
 */

void FUN_0042c448(int param_1,int param_2)

{
  if (param_2 != *(int *)(param_1 + 0x60)) {
    *(int *)(param_1 + 0x60) = param_2;
    *(undefined1 *)(param_1 + 0x4a) = 0;
    FUN_0042d260(param_1,0xb00d,0,0);
  }
  return;
}

