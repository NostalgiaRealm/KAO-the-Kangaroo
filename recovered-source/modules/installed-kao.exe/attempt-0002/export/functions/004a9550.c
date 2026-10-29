/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a9550 reviewed_ilt_target_004a9550
 * Signature and identifiers may be inferred. Body: 004a9550-004a96cb
 * Decompiler message: 
 */

void reviewed_ilt_target_004a9550(int param_1)

{
  if (*(int *)(param_1 + 0x1c) == 1) {
    (**(code **)(param_1 + 0x20))(param_1,1);
    if (((*(uint *)(param_1 + 0x34) & 0x8600) == 0) || (*(int *)(param_1 + 0x6c) < 0)) {
      thunk_FUN_00494f00(*(undefined4 *)(param_1 + 0x3c),*(undefined4 *)(param_1 + 0x38),
                         &DAT_0057d728,*(undefined4 *)(param_1 + 0x44));
      if ((*(byte *)(param_1 + 0x34) & 0x10) != 0) {
        thunk_FUN_004a8a60(&DAT_006357b0,param_1);
      }
    }
    else {
      thunk_FUN_004a8e20(&DAT_006357b0,param_1,DAT_00557d3c - *(int *)(param_1 + 0x6c));
      thunk_FUN_00494f00(*(undefined4 *)(param_1 + 0x3c),&DAT_006357b0,&DAT_0057d728,
                         *(undefined4 *)(param_1 + 0x48));
    }
  }
  if (*(int *)(param_1 + 0x1c) == 0) {
    (**(code **)(param_1 + 0x20))(param_1,1);
    if (((*(uint *)(param_1 + 0x34) & 0x8600) == 0) || (*(int *)(param_1 + 0x6c) < 0)) {
      thunk_FUN_00494f00(*(undefined4 *)(param_1 + 0x3c),*(undefined4 *)(param_1 + 0x38),
                         &DAT_0057d728,*(undefined4 *)(param_1 + 0x44));
      if ((*(byte *)(param_1 + 0x34) & 0x10) != 0) {
        thunk_FUN_004a8a60(&DAT_006357b0,param_1);
      }
    }
    else {
      thunk_FUN_004a8e20(&DAT_006357b0,param_1,DAT_00557d3c - *(int *)(param_1 + 0x6c));
      thunk_FUN_00494f00(*(undefined4 *)(param_1 + 0x3c),&DAT_006357b0,&DAT_0057d728,
                         *(undefined4 *)(param_1 + 0x48));
    }
  }
  if (*(int *)(param_1 + 0x1c) == 2) {
    (**(code **)(param_1 + 0x20))(param_1,1);
    if (((*(uint *)(param_1 + 0x34) & 0x8600) == 0) || (*(int *)(param_1 + 0x6c) < 0)) {
      thunk_FUN_00494f00(*(undefined4 *)(param_1 + 0x3c),*(undefined4 *)(param_1 + 0x38),
                         &DAT_0057d728,*(undefined4 *)(param_1 + 0x44));
    }
    else {
      thunk_FUN_004a8e20(&DAT_006357b0,param_1,DAT_00557d3c - *(int *)(param_1 + 0x6c));
      thunk_FUN_00494f00(*(undefined4 *)(param_1 + 0x3c),&DAT_006357b0,&DAT_0057d728,
                         *(undefined4 *)(param_1 + 0x48));
      if ((*(byte *)(param_1 + 0x34) & 0x10) != 0) {
        thunk_FUN_004a8a60(&DAT_006357b0,param_1);
        return;
      }
    }
  }
  return;
}

