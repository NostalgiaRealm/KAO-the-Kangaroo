/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004594a0 FUN_004594a0
 * Signature and identifiers may be inferred. Body: 004594a0-00459511
 * Decompiler message: 
 */

int * FUN_004594a0(int *param_1,char param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar1;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe4;
  undefined4 in_stack_ffffffe8;
  
  cVar1 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe4,in_stack_ffffffe8);
    param_3 = extraout_ECX;
    cVar1 = extraout_DL;
  }
  FUN_0041949c(param_1,'\0',param_3);
  FUN_0045a454((int)param_1,extraout_EDX,extraout_ECX_00);
  *(undefined1 *)((int)param_1 + 0x37) = DAT_0047bc40;
  *(undefined1 *)((int)param_1 + 0x35) = DAT_0047bc41;
  *(undefined1 *)((int)param_1 + 0x3a) = DAT_0047bc42;
  *(undefined1 *)((int)param_1 + 0x36) = DAT_0047bc43;
  *(undefined1 *)(param_1 + 0xe) = DAT_0047bc44;
  *(undefined1 *)((int)param_1 + 0x39) = DAT_0047bc45;
  *(undefined1 *)((int)param_1 + 0x3b) = DAT_0047bc46;
  *(undefined1 *)(param_1 + 0xd) = DAT_0047bc47;
  if (cVar1 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffe4;
  }
  return param_1;
}

