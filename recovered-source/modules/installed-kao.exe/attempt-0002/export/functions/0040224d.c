/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040224d thunk_FUN_0043d6b0
 * Signature and identifiers may be inferred. Body: 0040224d-00402251
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043d6b0(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)(param_1 * 0x200 + 0x110 + DAT_00635744);
  if (*piVar1 != 0) {
    *piVar1 = 0;
    return 1;
  }
  return 0;
}

