/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401069 thunk_FUN_004191a0
 * Signature and identifiers may be inferred. Body: 00401069-0040106d
 * Decompiler message: 
 */

void thunk_FUN_004191a0(int param_1,undefined4 param_2,undefined4 param_3,int param_4,
                       undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  param_1 = param_1 * 0x18;
  thunk_FUN_0040fb60(param_2,param_3,param_4,1);
  if (param_4 == 0) {
    thunk_FUN_00415af0(param_2,param_5);
  }
  *(undefined4 *)(&DAT_00522e38 + param_1) = 0;
  *(undefined4 *)(&DAT_00522e44 + param_1) = param_2;
  *(undefined4 *)(&DAT_00522e48 + param_1) = param_6;
  *(undefined4 *)(&DAT_00522e4c + param_1) = param_7;
  return;
}

