/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004011cc thunk_FUN_0043e230
 * Signature and identifiers may be inferred. Body: 004011cc-004011d0
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043e230(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)(param_1 * 0xa0 + 0x78 + DAT_0063576c);
  if (*piVar1 != 0) {
    *piVar1 = 0;
    return 1;
  }
  return 0;
}

