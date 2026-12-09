/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004440a4 FUN_004440a4
 * Signature and identifiers may be inferred. Body: 004440a4-00444135
 * Decompiler message: 
 */

void FUN_004440a4(int param_1,int *param_2,int param_3)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int iVar6;
  int local_14;
  
  uVar2 = FUN_00402fbc(param_2,(int)&PTR_FUN_00428278);
  if ((char)uVar2 == '\0') {
    iVar3 = FUN_0042f2fc(param_1);
    local_14 = -1;
    iVar4 = FUN_00414904(param_1);
    if (-1 < iVar4 + -1) {
      iVar6 = 0;
      do {
        piVar5 = (int *)FUN_004148d8(param_1,iVar6);
        cVar1 = FUN_00403020(piVar5,extraout_EDX,extraout_ECX);
        if ((cVar1 == '\0') && (local_14 = local_14 + 1, local_14 == param_3 - iVar3)) {
          FUN_00414914((int)param_2,iVar6);
          return;
        }
        iVar6 = iVar6 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  else {
    FUN_00432970(param_1,param_2,param_3);
  }
  return;
}

