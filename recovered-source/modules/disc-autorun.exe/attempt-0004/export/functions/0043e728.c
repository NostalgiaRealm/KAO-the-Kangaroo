/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043e728 FUN_0043e728
 * Signature and identifiers may be inferred. Body: 0043e728-0043e739
 * Decompiler message: 
 */

void FUN_0043e728(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[9]) {
    *(char *)(param_1 + 9) = param_2;
    *(undefined1 *)((int)param_1 + 0x35) = 0;
    FUN_0043e028(param_1);
  }
  return;
}

