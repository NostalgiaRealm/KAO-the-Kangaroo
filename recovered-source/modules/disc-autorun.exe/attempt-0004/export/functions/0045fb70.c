/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045fb70 FUN_0045fb70
 * Signature and identifiers may be inferred. Body: 0045fb70-0045fb9b
 * Decompiler message: 
 */

int FUN_0045fb70(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 0;
  iVar1 = 0;
  if (0 < param_2) {
    do {
      if ((iVar2 < *(int *)(param_1 + 0x1c)) && (0 < *(int *)(param_1 + 0x18))) {
        iVar2 = *(int *)(param_1 + 0x1c);
        iVar3 = param_1;
      }
      iVar1 = iVar1 + 1;
      param_1 = param_1 + 0x20;
    } while (iVar1 < param_2);
  }
  return iVar3;
}

