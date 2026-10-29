/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455784 FUN_00455784
 * Signature and identifiers may be inferred. Body: 00455784-004557d0
 * Decompiler message: 
 */

int FUN_00455784(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  if (*(char *)(param_1 + 0x1f9) == '\0') {
    iVar3 = -1;
  }
  else {
    iVar1 = FUN_00455768(param_1);
    if (-1 < iVar1 + -1) {
      iVar4 = 0;
      do {
        iVar2 = FUN_0040f860(*(undefined4 **)(*(int *)(param_1 + 500) + 0x240),iVar4);
        if (*(char *)(iVar2 + 0x1f9) != '\0') {
          iVar3 = iVar3 + 1;
        }
        iVar4 = iVar4 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  return iVar3;
}

