/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004510b0 reviewed_launcher_004510b0
 * Signature and identifiers may be inferred. Body: 004510b0-00451152
 * Decompiler message: 
 */

int * reviewed_launcher_004510b0(int *param_1,char param_2,int *param_3)

{
  int iVar1;
  int *piVar2;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe4;
  undefined4 in_stack_ffffffe8;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe4,in_stack_ffffffe8);
    param_3 = extraout_ECX;
    cVar3 = extraout_DL;
  }
  piVar2 = FUN_004503b0((int *)&DAT_0045018c,'\x01',param_3);
  param_1[0x81] = (int)piVar2;
  iVar1 = param_1[0x81];
  *(int **)(iVar1 + 0x2c) = param_1;
  *(undefined1 **)(iVar1 + 0x28) = &LAB_00451574;
  FUN_00426b40(param_1,'\0',param_3);
  piVar2 = FUN_004177c8((int *)&PTR_FUN_00415b28,'\x01',extraout_ECX_00);
  param_1[0x80] = (int)piVar2;
  *(undefined1 *)(param_1 + 0x82) = 0;
  *(undefined1 *)((int)param_1 + 0x209) = 0;
  *(undefined1 *)((int)param_1 + 0x20a) = 0;
  param_1[0x83] = 4;
  param_1[0x84] = -1;
  param_1[0x10] = param_1[0x10] | 0x4000;
  if (cVar3 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe4;
  }
  return param_1;
}

