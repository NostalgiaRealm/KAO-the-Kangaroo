/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401131 thunk_FUN_00499f90
 * Signature and identifiers may be inferred. Body: 00401131-00401135
 * Decompiler message: 
 */

void thunk_FUN_00499f90(int param_1,undefined4 *param_2)

{
  if (param_1 != -1) {
    (&DAT_0063d4b4)[param_1 * 0x28] = *param_2;
    *(undefined4 *)(&DAT_0063d4b8 + param_1 * 0xa0) = param_2[1];
    *(undefined4 *)(&DAT_0063d4bc + param_1 * 0xa0) = param_2[2];
  }
  return;
}

