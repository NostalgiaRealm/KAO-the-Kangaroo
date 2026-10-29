/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044d50c FUN_0044d50c
 * Signature and identifiers may be inferred. Body: 0044d50c-0044d58e
 * Decompiler message: 
 */

int * FUN_0044d50c(int *param_1,char param_2,int *param_3)

{
  undefined4 uVar1;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe4;
  undefined4 in_stack_ffffffe8;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe4,in_stack_ffffffe8);
    param_3 = extraout_ECX;
    cVar2 = extraout_DL;
  }
  FUN_004270cc(param_1,'\0',param_3);
  FUN_0040f704((int *)param_3[0x7e],(int)param_1);
  FUN_0042c1d4(param_1,0,extraout_ECX_00);
  uVar1 = (**(code **)(*param_3 + 0x4c))();
  (**(code **)(*param_1 + 0x5c))(param_1,uVar1);
  FUN_0042c424((int)param_1,'\0');
  param_1[0x43] = (int)param_3;
  param_1[0x42] = (int)&LAB_0044d93c;
  (**(code **)(*param_1 + 0x60))(param_1,param_3);
  if (cVar2 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe4;
  }
  return param_1;
}

