/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454d70 FUN_00454d70
 * Signature and identifiers may be inferred. Body: 00454d70-00454dde
 * Decompiler message: 
 */

void FUN_00454d70(int param_1,int param_2)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  if (*(int *)(param_1 + 0x1fc) != 0) {
    FUN_00438bd0(*(int *)(param_1 + 0x1fc),*(int *)(param_1 + 0x1f8));
  }
  *(int *)(param_1 + 0x1fc) = param_2;
  if (param_2 != 0) {
    FUN_00438c14(param_2,*(int *)(param_1 + 0x1f8));
    FUN_004143b4(*(int *)(param_1 + 0x1fc),param_1,extraout_ECX);
    iVar1 = FUN_00437f30(*(int **)(param_1 + 0x1fc));
    FUN_0042d260(param_1,0x1303,0,iVar1);
    return;
  }
  FUN_0042d260(param_1,0x1303,0,0);
  return;
}

