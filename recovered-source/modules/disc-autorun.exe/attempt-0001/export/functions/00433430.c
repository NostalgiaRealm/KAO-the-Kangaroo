/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00433430 FUN_00433430
 * Signature and identifiers may be inferred. Body: 00433430-0043348a
 * Decompiler message: 
 */

int * FUN_00433430(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    param_3 = extraout_ECX;
    cVar2 = extraout_DL;
  }
  FUN_0042b4c0(param_1,'\0',param_3);
  piVar1 = FUN_004177c8((int *)&PTR_FUN_0042789c,'\x01',extraout_ECX_00);
  param_1[0x48] = (int)piVar1;
  FUN_0042b050(piVar1,(int)param_1);
  if (cVar2 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

