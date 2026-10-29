/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401af5 thunk_FUN_0042c3f0
 * Signature and identifiers may be inferred. Body: 00401af5-00401af9
 * Decompiler message: 
 */

void thunk_FUN_0042c3f0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                       undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  *(undefined4 *)(param_1 + 0x3e0) = param_7;
  *(undefined4 *)(param_1 + 1000) = param_4;
  *(undefined4 *)(param_1 + 0x3ec) = param_5;
  *(undefined4 *)(param_1 + 0x3f0) = param_2;
  *(undefined4 *)(param_1 + 0x3f4) = param_3;
  *(undefined4 *)(param_1 + 0x3e4) = 0;
  *(undefined4 *)(param_1 + 0x3f8) = param_8;
  *(undefined4 *)(param_1 + 0x404) = param_6;
  thunk_FUN_0042bf60(param_1);
  return;
}

