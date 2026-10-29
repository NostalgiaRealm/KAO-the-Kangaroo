/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402cf2 thunk_FUN_0043de60
 * Signature and identifiers may be inferred. Body: 00402cf2-00402cf6
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043de60(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0x200 + DAT_0063573c;
  if (*(int *)(iVar1 + 0x84) != 0) {
    *(undefined4 *)(iVar1 + 0x84) = 0;
    return 1;
  }
  return 0;
}

