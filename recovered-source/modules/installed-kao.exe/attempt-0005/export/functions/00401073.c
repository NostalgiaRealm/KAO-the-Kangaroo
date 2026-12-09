/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401073 thunk_FUN_0040ece0
 * Signature and identifiers may be inferred. Body: 00401073-00401077
 * Decompiler message: 
 */

undefined4 thunk_FUN_0040ece0(int param_1,int param_2)

{
  if (param_2 == 0) {
    param_1 = param_1 * 0x2e0;
    *(undefined4 *)(param_1 + 0x513aa0) = 0;
    *(undefined4 *)(param_1 + 0x513aa4) = 0;
    if (*(int *)(param_1 + 0x513ad4) != -1) {
      thunk_FUN_0043ca30(*(undefined4 *)(param_1 + 0x513964));
    }
  }
  else {
    param_1 = param_1 * 0x2e0;
    *(uint *)(param_1 + 0x513aa0) = *(uint *)(param_1 + 0x513aa0) | 1;
    if (*(int *)(param_1 + 0x513ad4) != -1) {
      thunk_FUN_0043cac0(*(undefined4 *)(param_1 + 0x513964));
      return 1;
    }
  }
  return 1;
}

