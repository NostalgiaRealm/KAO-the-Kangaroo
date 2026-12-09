/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045831c reviewed_launcher_0045831c
 * Signature and identifiers may be inferred. Body: 0045831c-00458437
 * Decompiler message: 
 */

int * reviewed_launcher_0045831c(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  int iVar2;
  HDC hdc;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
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
  FUN_0042530c(param_1,'\0',param_3);
  piVar1 = FUN_00456d04((int *)&PTR_reviewed_launcher_004571bc_00453498,'\x01',(int)param_1,0);
  param_1[0x87] = (int)piVar1;
  piVar1 = FUN_00456d04((int *)&PTR_reviewed_launcher_004571bc_00453498,'\x01',(int)param_1,1);
  param_1[0x88] = (int)piVar1;
  piVar1 = FUN_004572ec((int *)&PTR_FUN_0045352c,'\x01',(int)param_1);
  param_1[0x89] = (int)piVar1;
  iVar2 = FUN_00402e14((int *)&PTR_FUN_00457750,'\x01',extraout_ECX_00);
  param_1[0x8c] = iVar2;
  *(int **)(iVar2 + 0xc) = param_1;
  FUN_004325c0((int)param_1,'\x01');
  FUN_0042bb20(param_1,0xb9);
  FUN_0042bb40(param_1,0x59);
  FUN_00424690(param_1,'\0');
  *(undefined1 *)(param_1 + 0x7a) = 0;
  *(undefined1 *)(param_1 + 0x90) = 1;
  FUN_0045898c((int)param_1,'\x01');
  hdc = GetDC((HWND)0x0);
  iVar2 = GetDeviceCaps(hdc,0x5a);
  param_1[0x8b] = iVar2;
  param_1[0x91] = (int)&PTR_reviewed_launcher_004576dc_004536cc;
  ReleaseDC((HWND)0x0,hdc);
  *(char *)(param_1 + 0x8a) = (char)param_1[0x83];
  FUN_0042d260((int)param_1,0xb03d,0,0);
  if (cVar3 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

