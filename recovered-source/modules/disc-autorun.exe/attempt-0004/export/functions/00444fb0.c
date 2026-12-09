/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444fb0 reviewed_launcher_00444fb0
 * Signature and identifiers may be inferred. Body: 00444fb0-00444ff7
 * Decompiler message: 
 */

void reviewed_launcher_00444fb0(int param_1,undefined4 param_2)

{
  int iVar1;
  
  FUN_00431a40(param_1,param_2);
  if (*(char *)(param_1 + 0x138) == '\0') {
    if (*(int *)(param_1 + 0x60) == -0x7ffffff1) {
      iVar1 = FUN_00444f98(param_1);
      FUN_0042c448(param_1,iVar1);
    }
  }
  else {
    iVar1 = FUN_00444f98(param_1);
    if (iVar1 == *(int *)(param_1 + 0x60)) {
      FUN_0042c448(param_1,-0x7ffffff1);
      return;
    }
  }
  return;
}

