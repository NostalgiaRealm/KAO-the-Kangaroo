/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004024b4 thunk_FUN_0042c9f0
 * Signature and identifiers may be inferred. Body: 004024b4-004024b8
 * Decompiler message: 
 */

void thunk_FUN_0042c9f0(int param_1,int param_2)

{
  if ((*(int *)(param_1 + 0x308) == 0) && (param_2 == 0)) {
    *(undefined4 *)(param_1 + 0x3e4) = 1;
    *(undefined4 *)(param_1 + 0x3fc) = 0;
    *(undefined4 *)(param_1 + 0x400) = 0;
    thunk_FUN_0042bf60(param_1);
  }
  thunk_FUN_0042a550(param_1);
  return;
}

