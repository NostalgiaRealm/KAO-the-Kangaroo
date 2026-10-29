/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401c7b thunk_FUN_0043fa60
 * Signature and identifiers may be inferred. Body: 00401c7b-00401c7f
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043fa60(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0x200 + DAT_00635754;
  if (*(int *)(iVar1 + 0x84) != 0) {
    *(undefined4 *)(iVar1 + 0x84) = 0;
    return 1;
  }
  return 0;
}

