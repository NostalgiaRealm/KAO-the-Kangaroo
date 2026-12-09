/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044d6c4 FUN_0044d6c4
 * Signature and identifiers may be inferred. Body: 0044d6c4-0044d74d
 * Decompiler message: 
 */

int * FUN_0044d6c4(int *param_1,char param_2,int *param_3)

{
  int iVar1;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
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
  FUN_00423c74(param_1,'\0',param_3);
  param_1[0x10] = 0xa0;
  iVar1 = FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',extraout_ECX_00);
  param_1[0x7e] = iVar1;
  iVar1 = FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',extraout_ECX_01);
  param_1[0x7f] = iVar1;
  *(int **)(iVar1 + 0x24) = param_1;
  *(code **)(iVar1 + 0x20) = FUN_0044d974;
  param_1[0x80] = -1;
  param_1[0x81] = 1;
  if (cVar2 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

