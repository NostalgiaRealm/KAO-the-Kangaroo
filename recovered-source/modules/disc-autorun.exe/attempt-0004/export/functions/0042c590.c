/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c590 reviewed_launcher_0042c590
 * Signature and identifiers may be inferred. Body: 0042c590-0042c5b3
 * Decompiler message: 
 */

void reviewed_launcher_0042c590(int *param_1,char param_2)

{
  if (param_1[9] != 0) {
    if (param_2 == '\0') {
      FUN_0042c510(param_1,0);
    }
    else {
      FUN_0042c510(param_1,*(int *)(*(int *)(param_1[9] + 0x134) + 8) + -1);
    }
  }
  return;
}

