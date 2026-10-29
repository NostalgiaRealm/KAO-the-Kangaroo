/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0049bcf0 FUN_0049bcf0
 * Signature and identifiers may be inferred. Body: 0049bcf0-0049bdee
 * Decompiler message: 
 */

void FUN_0049bcf0(int param_1,undefined4 param_2,int param_3,int param_4,int param_5)

{
  undefined4 uVar1;
  undefined2 local_38;
  int local_36;
  undefined4 local_32;
  undefined4 local_2e;
  undefined4 local_2a;
  int local_26;
  int local_22;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined4 local_1a;
  int local_16;
  int local_12;
  int local_e;
  undefined4 local_a;
  undefined4 local_6;
  
  uVar1 = thunk_FUN_0049af10(param_5,1,0x17,s_C__Tate_Tatuator_denis_asrc_save_004deff4);
  local_16 = param_3 * param_4;
  local_36 = local_16 + 0x436;
  local_38 = 0x4d42;
  local_32 = 0;
  local_2e = 0x436;
  local_2a = 0x28;
  local_26 = param_3;
  local_22 = param_4;
  local_1e = 0;
  local_1c = 0;
  local_1a = 0;
  local_12 = param_3;
  local_e = param_4;
  local_a = 0x100;
  local_6 = 0x100;
  thunk_FUN_0049aa00(&local_38,0x36,uVar1,0x29,s_C__Tate_Tatuator_denis_asrc_save_004deff4);
  thunk_FUN_0049aa00(param_2,0x400,uVar1,0x2a,s_C__Tate_Tatuator_denis_asrc_save_004deff4);
  if (-1 < param_4 + -1) {
    param_1 = (param_4 + -1) * param_3 + param_1;
    param_5 = param_4;
    do {
      thunk_FUN_0049aa00(param_1,param_3,uVar1,0x2d,s_C__Tate_Tatuator_denis_asrc_save_004deff4);
      param_1 = param_1 - param_3;
      param_5 = param_5 + -1;
    } while (param_5 != 0);
  }
  thunk_FUN_0049aa80(uVar1,0x30,s_C__Tate_Tatuator_denis_asrc_save_004deff4);
  return;
}

