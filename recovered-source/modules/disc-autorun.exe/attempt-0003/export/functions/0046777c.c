/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046777c FUN_0046777c
 * Signature and identifiers may be inferred. Body: 0046777c-00467853
 * Decompiler message: 
 */

void FUN_0046777c(int *param_1)

{
  bool bVar1;
  char cVar2;
  undefined3 extraout_var;
  int iVar3;
  int iVar4;
  int local_14;
  
  local_14 = 0;
  iVar3 = param_1[0xf];
  for (iVar4 = 0; iVar4 < param_1[0xd]; iVar4 = iVar4 + 1) {
    cVar2 = FUN_00467258(param_1,*(int *)(iVar3 + 0x10));
    local_14 = local_14 + CONCAT31(extraout_var,cVar2);
    iVar3 = iVar3 + 0x54;
  }
  if (((param_1[0x2b] == 0) && (*(int *)((int)param_1 + 0xd9) == 0)) && (param_1[0xc] == 8)) {
    bVar1 = true;
    iVar3 = param_1[0xf];
    for (iVar4 = 0; iVar4 < param_1[0xd]; iVar4 = iVar4 + 1) {
      if ((1 < *(int *)(iVar3 + 0x14)) || (1 < *(int *)(iVar3 + 0x18))) {
        bVar1 = false;
      }
      iVar3 = iVar3 + 0x54;
    }
    if ((local_14 != 0) && (bVar1)) {
      bVar1 = false;
      *(undefined4 *)(*param_1 + 0x14) = 0x4a;
      (**(code **)(*param_1 + 4))(param_1,0);
    }
  }
  else {
    bVar1 = false;
  }
  if (param_1[0x2b] == 0) {
    if (*(int *)((int)param_1 + 0xd9) == 0) {
      if (bVar1) {
        FUN_00467440(param_1,0xc0);
      }
      else {
        FUN_00467440(param_1,0xc1);
      }
    }
    else {
      FUN_00467440(param_1,0xc2);
    }
  }
  else {
    FUN_00467440(param_1,0xc9);
  }
  return;
}

