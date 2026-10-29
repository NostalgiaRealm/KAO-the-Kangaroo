/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004431d8 reviewed_launcher_004431d8
 * Signature and identifiers may be inferred. Body: 004431d8-004431fb
 * Decompiler message: 
 */

void reviewed_launcher_004431d8(int param_1,int param_2)

{
  if ((*(int *)(param_2 + 8) == 0) && (*(char *)(*(int *)(param_1 + 500) + 0x1c) != '\0')) {
    FUN_004423e4(*(uint *)(param_1 + 500),param_2);
    return;
  }
  reviewed_launcher_004305d8();
  return;
}

