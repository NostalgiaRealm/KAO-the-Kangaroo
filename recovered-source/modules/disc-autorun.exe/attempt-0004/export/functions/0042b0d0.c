/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b0d0 reviewed_launcher_0042b0d0
 * Signature and identifiers may be inferred. Body: 0042b0d0-0042b118
 * Decompiler message: 
 */

void reviewed_launcher_0042b0d0(int *param_1,int *param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  
  uVar2 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_0042b0d0_00427af8);
  if ((char)uVar2 != '\0') {
    param_2[2] = param_1[2];
    param_2[3] = param_1[3];
    param_2[4] = param_1[4];
    iVar1 = param_1[2];
    param_2[2] = iVar1;
    FUN_00403020(param_2,iVar1,extraout_ECX);
    return;
  }
  FUN_0040ff54(param_1,param_2);
  return;
}

