/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00436f84 FUN_00436f84
 * Signature and identifiers may be inferred. Body: 00436f84-00436fb4
 * Decompiler message: 
 */

void FUN_00436f84(int *param_1,int *param_2,uint param_3)

{
  int *piVar1;
  undefined4 uVar2;
  
  FUN_00414740(param_1,param_2,param_3);
  piVar1 = (int *)param_2[0xb];
  uVar2 = FUN_00402fbc(piVar1,(int)&PTR_FUN_00436cdc);
  if ((char)uVar2 != '\0') {
    FUN_0043702c((int)param_1,(int)piVar1);
  }
  return;
}

