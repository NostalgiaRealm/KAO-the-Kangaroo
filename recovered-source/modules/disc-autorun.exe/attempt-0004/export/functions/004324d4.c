/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004324d4 FUN_004324d4
 * Signature and identifiers may be inferred. Body: 004324d4-004324f7
 * Decompiler message: 
 */

void FUN_004324d4(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x138)) {
    *(char *)(param_1 + 0x138) = param_2;
    *(undefined1 *)(param_1 + 0x160) = 0;
    FUN_0042d260(param_1,0xb010,0,0);
  }
  return;
}

