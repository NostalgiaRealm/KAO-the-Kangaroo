/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425dc0 FUN_00425dc0
 * Signature and identifiers may be inferred. Body: 00425dc0-00425e0a
 * Decompiler message: 
 */

void FUN_00425dc0(int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  
  iVar1 = (**(code **)(*(int *)param_1[0x7c] + 0x14))();
  if (0 < iVar1) {
    iVar1 = FUN_00425ad8(param_1);
    param_1[0x8a] = iVar1;
    piVar2 = (int *)FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',extraout_ECX);
    param_1[0x89] = (int)piVar2;
    (**(code **)(*piVar2 + 8))(piVar2,param_1[0x7c]);
  }
  FUN_0042f760(param_1);
  return;
}

