/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402ad1 thunk_FUN_0043e2d0
 * Signature and identifiers may be inferred. Body: 00402ad1-00402ad5
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043e2d0(int param_1,int param_2)

{
  *(int *)(param_1 * 0xa0 + 0x74 + DAT_0063576c) = param_2;
  if (param_2 == 0) {
    *(undefined4 *)(param_1 * 0xa0 + 0x78 + DAT_0063576c) = 0;
  }
  return 1;
}

