/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456660 reviewed_launcher_00456660
 * Signature and identifiers may be inferred. Body: 00456660-00456718
 * Decompiler message: 
 */

int * reviewed_launcher_00456660(int *param_1,char param_2,int *param_3)

{
  int *extraout_ECX;
  char extraout_DL;
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe8;
  undefined4 in_stack_ffffffec;
  
  cVar1 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe8,in_stack_ffffffec);
    param_3 = extraout_ECX;
    cVar1 = extraout_DL;
  }
  FUN_0042e400(param_1,'\0',param_3);
  FUN_0042bb20(param_1,0x96);
  FUN_0042bb40(param_1,0x2d);
  FUN_004325c0((int)param_1,'\x01');
  param_1[0x81] = 0;
  param_1[0x82] = 10;
  param_1[0x7d] = 1;
  param_1[0x7e] = 2;
  param_1[0x83] = 1;
  param_1[0x7f] = 0x14;
  *(undefined1 *)((int)param_1 + 0x1f1) = 0;
  *(undefined1 *)((int)param_1 + 0x1f2) = 1;
  *(undefined1 *)(param_1 + 0x7c) = 0;
  param_1[0x10] = param_1[0x10] & 0xffffff7f;
  *(undefined1 *)(param_1 + 0x80) = 1;
  if (cVar1 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

