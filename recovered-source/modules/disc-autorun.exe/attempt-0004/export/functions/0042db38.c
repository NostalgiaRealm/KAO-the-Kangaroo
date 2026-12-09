/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042db38 reviewed_launcher_0042db38
 * Signature and identifiers may be inferred. Body: 0042db38-0042db65
 * Decompiler message: 
 */

void reviewed_launcher_0042db38(int param_1,int param_2)

{
  if (*(char *)(param_1 + 0x4a) != '\0') {
    if (*(int *)(param_2 + 4) == 0) {
      FUN_0042c448(param_1,*(int *)(*(int *)(param_1 + 0x24) + 0x60));
    }
    else {
      FUN_0042c448(param_1,*(int *)(param_2 + 8));
    }
    *(undefined1 *)(param_1 + 0x4a) = 1;
  }
  return;
}

