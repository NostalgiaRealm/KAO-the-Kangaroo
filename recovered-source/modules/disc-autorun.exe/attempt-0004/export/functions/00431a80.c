/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00431a80 reviewed_launcher_00431a80
 * Signature and identifiers may be inferred. Body: 00431a80-00431abc
 * Decompiler message: 
 */

void reviewed_launcher_00431a80(int param_1,int param_2)

{
  if (*(char *)(param_1 + 0x160) != '\0') {
    if (*(int *)(param_2 + 4) == 0) {
      FUN_004324d4(param_1,*(char *)(*(int *)(param_1 + 0x24) + 0x138));
    }
    else {
      FUN_004324d4(param_1,*(int *)(param_2 + 8) != 0);
    }
    *(undefined1 *)(param_1 + 0x160) = 1;
  }
  return;
}

