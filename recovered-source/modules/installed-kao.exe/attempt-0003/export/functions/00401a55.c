/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401a55 reviewed_ilt_target_00494b90
 * Signature and identifiers may be inferred. Body: 00401a55-00401a59
 * Decompiler message: 
 */

void reviewed_ilt_target_00494b90(int param_1,int param_2)

{
  if ((param_2 != 0) || (*(int *)(param_1 + 0x8158) != 0)) {
    if (*(int *)(param_1 + 0x204c) == 1) {
      thunk_FUN_004946d0();
      *(undefined4 *)(param_1 + 0x8154) = 0;
      return;
    }
    thunk_FUN_00494980(param_1);
    *(undefined4 *)(param_1 + 0x8154) = 0;
  }
  return;
}

