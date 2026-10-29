/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00442754 FUN_00442754
 * Signature and identifiers may be inferred. Body: 00442754-00442814
 * Decompiler message: 
 */

void FUN_00442754(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  if ((*(byte *)(*(int *)(param_1 + 4) + 0x20) & 2) == 0) {
    iVar3 = *(int *)(param_1 + 0x14);
    if ((param_2 <= iVar3) && (iVar3 = param_2, param_2 < 0)) {
      iVar3 = 0;
    }
    iVar1 = *(int *)(param_1 + 0xc);
    if (iVar3 != iVar1) {
      *(int *)(param_1 + 0xc) = iVar3;
      if (*(char *)(param_1 + 0x18) == '\0') {
        FUN_00431f8c(*(int **)(param_1 + 4),iVar1 - iVar3,0);
      }
      else {
        FUN_00431f8c(*(int **)(param_1 + 4),0,iVar1 - iVar3);
      }
      if ((((*(byte *)(*(int **)(param_1 + 4) + 8) & 0x10) != 0) &&
          (piVar2 = FUN_00441ec4(*(int **)(param_1 + 4)), piVar2 != (int *)0x0)) &&
         (piVar2[0x8e] != 0)) {
        (**(code **)(*(int *)piVar2[0x8e] + 0xc))();
      }
    }
    FUN_00432394(*(int **)(param_1 + 4));
    iVar3 = (**(code **)PTR_DAT_0047cbb8)();
    if (iVar3 != *(int *)(param_1 + 0xc)) {
      FUN_00432394(*(int **)(param_1 + 4));
      (**(code **)PTR_DAT_0047cdb0)();
    }
  }
  else {
    *(int *)(param_1 + 0xc) = param_2;
  }
  return;
}

