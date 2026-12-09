/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044426c reviewed_launcher_0044426c
 * Signature and identifiers may be inferred. Body: 0044426c-004442a0
 * Decompiler message: 
 */

void reviewed_launcher_0044426c(int *param_1,int *param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  
  if ((param_2 != (int *)param_1[9]) && (param_1 != param_2)) {
    if ((int *)param_1[9] == (int *)0x0) {
      FUN_0042f8fc(param_1);
      param_3 = extraout_ECX;
    }
    FUN_0042c188(param_1,param_2,param_3);
    if (param_1[9] == 0) {
      FUN_0042fa94(param_1);
    }
  }
  return;
}

