/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00443ddc reviewed_launcher_00443ddc
 * Signature and identifiers may be inferred. Body: 00443ddc-00443e58
 * Decompiler message: 
 */

void reviewed_launcher_00443ddc(int *param_1,int param_2,int param_3)

{
  int *piVar1;
  char cVar2;
  int nNumber;
  int nNumber_00;
  int iVar3;
  int nDenominator;
  
  FUN_0044300c((int)param_1,param_2,param_3);
  FUN_00431ee4((int)param_1,param_2,param_3);
  cVar2 = func_0x00443eb8(param_1);
  if (cVar2 != '\0') {
    nNumber = FUN_0042bd64(param_1);
    iVar3 = param_2;
    nDenominator = param_3;
    nNumber_00 = FUN_0042bd20(param_1);
    iVar3 = MulDiv(nNumber_00,iVar3,nDenominator);
    FUN_00444160(param_1,iVar3);
    iVar3 = MulDiv(nNumber,param_2,param_3);
    FUN_00444190(param_1,iVar3);
  }
  piVar1 = (int *)param_1[0x16];
  iVar3 = FUN_0041712c((int)piVar1);
  iVar3 = MulDiv(iVar3,param_2,param_3);
  FUN_00417148(piVar1,iVar3);
  return;
}

