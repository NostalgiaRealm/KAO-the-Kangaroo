/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044d974 FUN_0044d974
 * Signature and identifiers may be inferred. Body: 0044d974-0044d9ad
 * Decompiler message: 
 */

void FUN_0044d974(int *param_1)

{
  int iVar1;
  
  if ((char)param_1[0x82] == '\0') {
    iVar1 = (**(code **)(*(int *)param_1[0x7f] + 0x14))();
    if (iVar1 <= param_1[0x80]) {
      iVar1 = (**(code **)(*(int *)param_1[0x7f] + 0x14))();
      param_1[0x80] = iVar1 + -1;
    }
    FUN_0044daec(param_1);
  }
  return;
}

