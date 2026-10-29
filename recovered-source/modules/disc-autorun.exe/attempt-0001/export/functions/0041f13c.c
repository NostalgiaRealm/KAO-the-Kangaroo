/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041f13c FUN_0041f13c
 * Signature and identifiers may be inferred. Body: 0041f13c-0041f19a
 * Decompiler message: 
 */

int * FUN_0041f13c(int *param_1,char param_2,char *param_3,char *param_4,char *param_5)

{
  char *extraout_ECX;
  char extraout_DL;
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar1 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    param_3 = extraout_ECX;
    cVar1 = extraout_DL;
  }
  FUN_00402e14(param_1,'\0',param_3);
  FUN_00403ca0(param_1 + 1,param_3);
  FUN_00403ca0(param_1 + 2,param_5);
  FUN_00403ca0(param_1 + 3,param_4);
  if (cVar1 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

