/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044d1e4 FUN_0044d1e4
 * Signature and identifiers may be inferred. Body: 0044d1e4-0044d231
 * Decompiler message: 
 */

int * FUN_0044d1e4(int *param_1,char param_2,int *param_3)

{
  HWND pHVar1;
  int *extraout_ECX;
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
  *(undefined1 *)(param_1 + 0xe) = 1;
  param_1[9] = 1000;
  pHVar1 = FUN_00441c9c();
  param_1[10] = (int)pHVar1;
  if (cVar2 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

