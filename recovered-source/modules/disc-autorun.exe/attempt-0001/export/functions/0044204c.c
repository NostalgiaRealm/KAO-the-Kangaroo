/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044204c FUN_0044204c
 * Signature and identifiers may be inferred. Body: 0044204c-00442082
 * Decompiler message: 
 */

void FUN_0044204c(int param_1)

{
  undefined4 uVar1;
  
  if (*(char *)(param_1 + 0x18) == '\0') {
    uVar1 = FUN_00442204(param_1);
    if ((char)uVar1 != '\0') {
      uVar1 = FUN_0042c8cc(*(int *)(param_1 + 4));
      if ((char)uVar1 == '\0') {
        FUN_00442754(param_1,0);
      }
      else {
        FUN_00442754(param_1,*(int *)(param_1 + 0x10));
      }
    }
  }
  return;
}

