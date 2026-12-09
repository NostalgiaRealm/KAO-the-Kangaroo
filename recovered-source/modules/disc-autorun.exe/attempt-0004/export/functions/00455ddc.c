/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455ddc FUN_00455ddc
 * Signature and identifiers may be inferred. Body: 00455ddc-00455e63
 * Decompiler message: 
 */

int FUN_00455ddc(int param_1,int param_2,char param_3,char param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (*(int *)(*(int *)(param_1 + 0x240) + 8) != 0) {
    iVar1 = FUN_0040f8bc(*(int *)(param_1 + 0x240),param_2);
    iVar3 = iVar1;
    if (iVar1 == -1) {
      if (param_3 == '\0') {
        iVar1 = 0;
        iVar3 = iVar1;
      }
      else {
        iVar1 = *(int *)(*(int *)(param_1 + 0x240) + 8) + -1;
        iVar3 = iVar1;
      }
    }
    do {
      if (param_3 == '\0') {
        if (iVar1 == 0) {
          iVar1 = *(int *)(*(int *)(param_1 + 0x240) + 8);
        }
        iVar1 = iVar1 + -1;
      }
      else {
        iVar1 = iVar1 + 1;
        if (iVar1 == *(int *)(*(int *)(param_1 + 0x240) + 8)) {
          iVar1 = 0;
        }
      }
      iVar2 = FUN_0040f860(*(undefined4 **)(param_1 + 0x240),iVar1);
      if (param_4 == '\0') {
        return iVar2;
      }
      if (*(char *)(iVar2 + 0x1f8) != '\0') {
        return iVar2;
      }
    } while (iVar3 != iVar1);
  }
  return 0;
}

