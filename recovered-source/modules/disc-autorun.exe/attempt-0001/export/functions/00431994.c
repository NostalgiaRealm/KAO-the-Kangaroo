/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00431994 FUN_00431994
 * Signature and identifiers may be inferred. Body: 00431994-004319cd
 * Decompiler message: 
 */

void FUN_00431994(int *param_1)

{
  bool bVar1;
  undefined4 uVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar3;
  undefined4 uVar4;
  
  FUN_0042db28(param_1);
  bVar1 = FUN_00432690((int)param_1);
  uVar3 = extraout_var;
  if (bVar1) {
    uVar4 = 0;
    uVar2 = FUN_00416ebc(param_1[0x16]);
    FUN_0042d260((int)param_1,0x30,uVar2,uVar4);
    uVar3 = extraout_var_00;
  }
  FUN_0042f35c((int)param_1,CONCAT22(uVar3,0xb008));
  return;
}

