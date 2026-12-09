/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00447abc reviewed_launcher_00447abc
 * Signature and identifiers may be inferred. Body: 00447abc-00447b22
 * Decompiler message: 
 */

int * reviewed_launcher_00447abc(int *param_1,char param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar1;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar1 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    cVar1 = extraout_DL;
  }
  (**(code **)(*param_1 + 0xcc))(param_1,0);
  FUN_00442d4c((int)param_1,'\0');
  FUN_00444980((int)param_1,'\x05');
  FUN_00430dc8(param_1,'\x01',extraout_ECX);
  FUN_00444bc8(param_1,CONCAT31((int3)((uint)extraout_EDX >> 8),3),extraout_ECX_00);
  if (cVar1 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = 0;
  }
  return param_1;
}

