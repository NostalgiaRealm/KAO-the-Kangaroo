/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b890 FUN_0042b890
 * Signature and identifiers may be inferred. Body: 0042b890-0042b8d0
 * Decompiler message: 
 */

void FUN_0042b890(int *param_1,int param_2,char param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  FUN_00414600((int)param_1,param_2,param_3);
  if (param_3 == '\x01') {
    if (param_2 == param_1[0x1b]) {
      FUN_0042c274(param_1,(int *)0x0);
    }
    else {
      iVar1 = FUN_0042b704((int)param_1);
      if (param_2 == iVar1) {
        FUN_0042b734(param_1,0,extraout_ECX);
      }
    }
  }
  return;
}

