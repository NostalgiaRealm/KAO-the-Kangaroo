/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00471408 reviewed_launcher_00471408
 * Signature and identifiers may be inferred. Body: 00471408-0047145c
 * Decompiler message: 
 */

int * reviewed_launcher_00471408(int *param_1,char param_2,int *param_3)

{
  int iVar1;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe8;
  undefined4 in_stack_ffffffec;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe8,in_stack_ffffffec);
    param_3 = extraout_ECX;
    cVar2 = extraout_DL;
  }
  FUN_004142d4(param_1,'\0',param_3);
  iVar1 = FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',extraout_ECX_00);
  param_1[0xc] = iVar1;
  *(undefined2 *)((int)param_1 + 0x36) = 1;
  param_1[9] = -1;
  *(undefined1 *)(param_1 + 0xe) = 1;
  if (cVar2 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

