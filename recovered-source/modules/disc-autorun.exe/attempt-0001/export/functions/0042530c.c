/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042530c FUN_0042530c
 * Signature and identifiers may be inferred. Body: 0042530c-0042538f
 * Decompiler message: 
 */

int * FUN_0042530c(int *param_1,char param_2,int *param_3)

{
  int iVar1;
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
  FUN_004245c8(param_1,'\0',param_3);
  FUN_0042bb20(param_1,0xb9);
  FUN_0042bb40(param_1,0x59);
  FUN_00424690(param_1,'\0');
  *(undefined1 *)((int)param_1 + 0x20e) = 1;
  *(undefined1 *)((int)param_1 + 0x20f) = 1;
  iVar1 = FUN_00402e14((int *)&PTR_FUN_00423ad0,'\x01',extraout_ECX_00);
  param_1[0x82] = iVar1;
  *(int **)(iVar1 + 0xc) = param_1;
  if (cVar2 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

