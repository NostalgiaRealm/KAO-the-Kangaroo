/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00419130 reviewed_ilt_target_00419130
 * Signature and identifiers may be inferred. Body: 00419130-0041917d
 * Decompiler message: 
 */

void reviewed_ilt_target_00419130
               (int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  param_1 = param_1 * 0x18;
  thunk_FUN_00454590(param_2,param_3,param_4,1,1,0);
  *(undefined4 *)(&DAT_00522e44 + param_1) = param_2;
  *(undefined4 *)(&DAT_00522e38 + param_1) = 1;
  *(undefined4 *)(&DAT_00522e3c + param_1) = param_5;
  *(undefined4 *)(&DAT_00522e40 + param_1) = param_6;
  *(undefined4 *)(&DAT_00522e4c + param_1) = param_7;
  return;
}

