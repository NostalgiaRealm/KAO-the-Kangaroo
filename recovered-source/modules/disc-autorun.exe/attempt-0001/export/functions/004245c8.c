/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004245c8 FUN_004245c8
 * Signature and identifiers may be inferred. Body: 004245c8-00424665
 * Decompiler message: 
 */

int * FUN_004245c8(int *param_1,char param_2,int *param_3)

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
  if (*PTR_DAT_0047cbc0 == '\0') {
    param_1[0x10] = 0x2b8;
  }
  else {
    param_1[0x10] = 0x2a8;
  }
  FUN_0042bb20(param_1,0x79);
  FUN_0042bb40(param_1,0x19);
  FUN_004325c0((int)param_1,'\x01');
  FUN_0042c46c((int)param_1,'\0');
  *(undefined1 *)(param_1 + 0x7d) = 1;
  *(undefined1 *)((int)param_1 + 0x1f7) = 1;
  *(undefined1 *)(param_1 + 0x7e) = 1;
  *(undefined1 *)((int)param_1 + 0x1f9) = 1;
  FUN_00424cd8(param_1);
  if (cVar1 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

