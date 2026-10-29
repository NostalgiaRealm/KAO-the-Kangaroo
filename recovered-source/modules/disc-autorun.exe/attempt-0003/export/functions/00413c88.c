/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00413c88 FUN_00413c88
 * Signature and identifiers may be inferred. Body: 00413c88-00413caf
 * Decompiler message: 
 */

void FUN_00413c88(undefined4 param_1,undefined4 param_2,uint param_3,int param_4)

{
  bool bVar1;
  uint extraout_ECX;
  uint extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int *piVar2;
  
  piVar2 = (int *)(param_4 + -4);
  while( true ) {
    bVar1 = FUN_004121bc(*piVar2,param_2,param_3);
    if (bVar1) break;
    FUN_00413d8c(*piVar2,extraout_EDX_00,extraout_ECX_00);
    param_3 = extraout_ECX;
    param_2 = extraout_EDX;
  }
  FUN_00412f04(*piVar2,extraout_EDX_00,extraout_ECX_00);
  return;
}

