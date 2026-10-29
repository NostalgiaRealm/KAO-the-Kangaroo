/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00442d4c FUN_00442d4c
 * Signature and identifiers may be inferred. Body: 00442d4c-00442d85
 * Decompiler message: 
 */

void FUN_00442d4c(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x1f8)) {
    *(char *)(param_1 + 0x1f8) = param_2;
    if (param_2 == '\0') {
      FUN_004428a4(*(int *)(param_1 + 0x1f0),0);
      FUN_004428a4(*(int *)(param_1 + 500),0);
    }
    else {
      FUN_00442d28(param_1);
    }
  }
  return;
}

