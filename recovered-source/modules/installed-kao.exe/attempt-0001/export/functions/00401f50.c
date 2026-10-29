/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401f50 thunk_FUN_00451640
 * Signature and identifiers may be inferred. Body: 00401f50-00401f54
 * Decompiler message: 
 */

void thunk_FUN_00451640(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 0x40) == 3) {
    thunk_FUN_0042cfb0(param_1,*(undefined2 *)(param_2 + 0x48));
  }
  else {
    thunk_FUN_004980a0(param_1,param_2);
  }
  thunk_FUN_0042d940(param_1,*(undefined4 *)(param_2 + 0x24));
  thunk_FUN_0042cef0(param_1,param_2 + 0x10);
  return;
}

