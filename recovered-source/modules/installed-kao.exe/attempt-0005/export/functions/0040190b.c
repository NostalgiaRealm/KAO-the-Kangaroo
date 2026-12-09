/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040190b thunk_FUN_00473c50
 * Signature and identifiers may be inferred. Body: 0040190b-0040190f
 * Decompiler message: 
 */

void __fastcall thunk_FUN_00473c50(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iStack_8;
  int iStack_4;
  
  iVar2 = 0;
  iStack_4 = 0;
  if (0 < *(int *)(param_1 + 4)) {
    iStack_8 = 0;
    do {
      iVar4 = *(int *)(param_1 + 8) + iStack_8;
      iVar3 = 0;
      if (0 < *(int *)(iVar4 + 4)) {
        do {
          puVar1 = (undefined4 *)(*(int *)(iVar4 + 8) + iVar2);
          if (puVar1[2] == 0) {
            thunk_FUN_0042ec60(s__s__unused_key___s___w_value___s_004dc7d8,
                               *(undefined4 *)(param_1 + 0xc),*puVar1,puVar1[1]);
          }
          iVar3 = iVar3 + 1;
        } while (iVar3 < *(int *)(iVar4 + 4));
      }
      iStack_4 = iStack_4 + 1;
      iStack_8 = iStack_8 + 0x10;
      iVar2 = iVar2 + 0xc;
    } while (iStack_4 < *(int *)(param_1 + 4));
  }
  return;
}

