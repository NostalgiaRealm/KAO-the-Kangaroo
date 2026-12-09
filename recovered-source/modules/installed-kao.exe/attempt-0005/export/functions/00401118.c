/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401118 thunk_FUN_0049bcf0
 * Signature and identifiers may be inferred. Body: 00401118-0040111c
 * Decompiler message: 
 */

void thunk_FUN_0049bcf0(int param_1,undefined4 param_2,int param_3,int param_4,int param_5)

{
  undefined4 uVar1;
  undefined2 uStack_38;
  int iStack_36;
  undefined4 uStack_32;
  undefined4 uStack_2e;
  undefined4 uStack_2a;
  int iStack_26;
  int iStack_22;
  undefined2 uStack_1e;
  undefined2 uStack_1c;
  undefined4 uStack_1a;
  int iStack_16;
  int iStack_12;
  int iStack_e;
  undefined4 uStack_a;
  undefined4 uStack_6;
  
  uVar1 = thunk_FUN_0049af10(param_5,1,0x17,s_C__Tate_Tatuator_denis_asrc_save_004deff4);
  iStack_16 = param_3 * param_4;
  iStack_36 = iStack_16 + 0x436;
  uStack_38 = 0x4d42;
  uStack_32 = 0;
  uStack_2e = 0x436;
  uStack_2a = 0x28;
  iStack_26 = param_3;
  iStack_22 = param_4;
  uStack_1e = 0;
  uStack_1c = 0;
  uStack_1a = 0;
  iStack_12 = param_3;
  iStack_e = param_4;
  uStack_a = 0x100;
  uStack_6 = 0x100;
  thunk_FUN_0049aa00(&uStack_38,0x36,uVar1,0x29,s_C__Tate_Tatuator_denis_asrc_save_004deff4);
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

