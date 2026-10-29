/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00419d74 FUN_00419d74
 * Signature and identifiers may be inferred. Body: 00419d74-00419db9
 * Decompiler message: 
 */

void FUN_00419d74(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar3 = *(int *)(*(int *)(param_1 + 4) + 8) + -1;
  if (-1 < iVar3) {
    do {
      iVar1 = FUN_0040f860(*(undefined4 **)(param_1 + 4),iVar3);
      uVar2 = thunk_FUN_00403054(iVar1,param_2);
      if ((char)uVar2 != '\0') {
        FUN_0040f750(*(int **)(param_1 + 4),iVar3);
        FUN_0040f750(*(int **)(param_1 + 8),iVar3);
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  return;
}

