/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042bc6c FUN_0042bc6c
 * Signature and identifiers may be inferred. Body: 0042bc6c-0042bcc0
 * Decompiler message: 
 */

void FUN_0042bc6c(int *param_1,int param_2,int *param_3)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00402fbc(param_1,(int)&LAB_00428794);
  if ((char)uVar1 == '\0') {
    FUN_0042c6e8((int)param_1,*(char *)((int)param_1 + 0x47),'\0');
  }
  if (param_2 == param_1[9]) {
    FUN_0042bce4(param_1,param_3);
  }
  else {
    FUN_0042d304((int)param_1,param_3);
  }
  if ((param_2 == 0) || (param_2 == -1)) {
    (**(code **)(*param_1 + 0x60))(param_1,0);
  }
  return;
}

