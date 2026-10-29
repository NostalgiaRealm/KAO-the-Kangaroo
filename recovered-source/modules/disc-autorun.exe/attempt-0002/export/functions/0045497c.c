/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045497c FUN_0045497c
 * Signature and identifiers may be inferred. Body: 0045497c-00454a34
 * Decompiler message: 
 */

int * FUN_0045497c(int *param_1,char param_2,int *param_3)

{
  int iVar1;
  int *piVar2;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  char extraout_DL;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    param_3 = extraout_ECX;
    cVar3 = extraout_DL;
  }
  FUN_0042e400(param_1,'\0',param_3);
  FUN_0042bb20(param_1,0x121);
  FUN_0042bb40(param_1,0xc1);
  FUN_004325c0((int)param_1,'\x01');
  param_1[0x10] = 0x81;
  iVar1 = FUN_00402e14((int *)&PTR_FUN_0045435c,'\x01',extraout_ECX_00);
  param_1[0x84] = iVar1;
  *(int **)(iVar1 + 0xc) = param_1;
  piVar2 = FUN_004177c8((int *)&PTR_FUN_0042789c,'\x01',extraout_ECX_01);
  param_1[0x7c] = (int)piVar2;
  FUN_0042b050(piVar2,(int)param_1);
  iVar1 = FUN_00402e14((int *)&DAT_004379e0,'\x01',extraout_ECX_02);
  param_1[0x7e] = iVar1;
  *(int **)(iVar1 + 0xc) = param_1;
  *(undefined1 **)(iVar1 + 8) = &LAB_00454de0;
  if (cVar3 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

