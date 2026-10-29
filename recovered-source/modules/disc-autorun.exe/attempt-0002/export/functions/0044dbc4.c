/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044dbc4 FUN_0044dbc4
 * Signature and identifiers may be inferred. Body: 0044dbc4-0044dc03
 * Decompiler message: 
 */

void FUN_0044dbc4(int *param_1)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  FUN_00431924(param_1);
  iVar3 = *(int *)(param_1[0x7e] + 8);
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      uVar1 = (**(code **)(*param_1 + 0x4c))();
      piVar2 = (int *)FUN_0040f860((undefined4 *)param_1[0x7e],iVar4);
      (**(code **)(*piVar2 + 0x5c))(piVar2,uVar1);
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return;
}

