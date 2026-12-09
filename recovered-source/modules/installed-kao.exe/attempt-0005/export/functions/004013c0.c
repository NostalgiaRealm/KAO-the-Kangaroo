/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004013c0 thunk_FUN_00499f20
 * Signature and identifiers may be inferred. Body: 004013c0-004013c4
 * Decompiler message: 
 */

void thunk_FUN_00499f20(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  if (param_1 != -1) {
    param_1 = param_1 * 0xa0;
    *(undefined4 *)(&DAT_0063d4c0 + param_1) = param_4;
    *(undefined4 *)(&DAT_0063d4c4 + param_1) = param_3;
    *(undefined4 *)(&DAT_0063d4c8 + param_1) = param_2;
  }
  return;
}

