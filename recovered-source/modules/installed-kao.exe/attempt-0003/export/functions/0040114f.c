/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040114f thunk_FUN_0041d3d0
 * Signature and identifiers may be inferred. Body: 0040114f-00401153
 * Decompiler message: 
 */

void thunk_FUN_0041d3d0(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if ((*(int *)(param_1 + 0x38) - 1U <= *(uint *)(param_1 + 0x34)) &&
     (*(int *)(param_1 + 0x228) == 4)) {
    uVar1 = thunk_FUN_00492000(s_boss_elect1_004cf268);
    thunk_FUN_004916c0(uVar1);
    uVar1 = thunk_FUN_00492000(s_boss_elect2_004cf298);
    thunk_FUN_004916c0(uVar1);
    uVar1 = thunk_FUN_00492000(s_boss_elect3_004cf288);
    thunk_FUN_004916c0(uVar1);
    uVar1 = thunk_FUN_00492000(s_boss_elect4_004cf278);
    thunk_FUN_004916c0(uVar1);
    iVar2 = *(int *)(param_1 + 0x2a0) + -1;
    *(undefined1 *)(param_1 + 0x60) = 0x22;
    *(int *)(param_1 + 0x2a0) = iVar2;
    if (iVar2 == 0) {
      *(undefined1 *)(param_1 + 0x60) = 8;
    }
  }
  return;
}

