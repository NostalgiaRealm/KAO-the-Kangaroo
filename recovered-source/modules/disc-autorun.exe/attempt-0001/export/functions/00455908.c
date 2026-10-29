/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455908 FUN_00455908
 * Signature and identifiers may be inferred. Body: 00455908-0045594b
 * Decompiler message: 
 */

void FUN_00455908(int param_1,char param_2)

{
  WPARAM WVar1;
  
  if (param_2 != *(char *)(param_1 + 0x1f9)) {
    if (param_2 == '\0') {
      WVar1 = FUN_00455784(param_1);
      *(undefined1 *)(param_1 + 0x1f9) = 0;
      FUN_00455ce4(*(int **)(param_1 + 500),param_1,WVar1);
    }
    else {
      *(undefined1 *)(param_1 + 0x1f9) = 1;
      FUN_00455ffc(*(int **)(param_1 + 500),param_1);
    }
  }
  return;
}

