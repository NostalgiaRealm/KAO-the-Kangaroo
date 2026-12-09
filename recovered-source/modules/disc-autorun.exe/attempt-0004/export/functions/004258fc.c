/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004258fc reviewed_launcher_004258fc
 * Signature and identifiers may be inferred. Body: 004258fc-004259ef
 * Decompiler message: 
 */

int * reviewed_launcher_004258fc(int *param_1,char param_2,int *param_3)

{
  int iVar1;
  int *piVar2;
  undefined1 *puVar3;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  char extraout_DL;
  char cVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar4 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    param_3 = extraout_ECX;
    cVar4 = extraout_DL;
  }
  FUN_0042e400(param_1,'\0',param_3);
  if (*PTR_DAT_0047cbc0 == '\0') {
    param_1[0x10] = 0x42b2;
  }
  else {
    param_1[0x10] = 0x42a2;
  }
  FUN_0042bb20(param_1,0x91);
  FUN_0042bb40(param_1,0x19);
  FUN_004325c0((int)param_1,'\x01');
  FUN_0042c46c((int)param_1,'\0');
  iVar1 = FUN_00402e14((int *)&PTR_FUN_00423bc4,'\x01',extraout_ECX_00);
  param_1[0x7c] = iVar1;
  *(int **)(iVar1 + 0xc) = param_1;
  piVar2 = FUN_004177c8((int *)&PTR_FUN_0042789c,'\x01',extraout_ECX_01);
  param_1[0x7d] = (int)piVar2;
  param_1[0x7f] = 0x10;
  *(undefined1 *)((int)param_1 + 0x1fa) = 0;
  puVar3 = FUN_00441be0();
  param_1[0x84] = (int)puVar3;
  puVar3 = FUN_00441be0();
  param_1[0x85] = (int)puVar3;
  param_1[0x81] = 8;
  param_1[0x8a] = -1;
  if (cVar4 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

