/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040f9a0 reviewed_ilt_target_0040f9a0
 * Signature and identifiers may be inferred. Body: 0040f9a0-0040fa3e
 * Decompiler message: 
 */

void reviewed_ilt_target_0040f9a0(int param_1)

{
  uint uVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  
  thunk_FUN_0042ebd0(s_mesh__DumpDisplayLists_004cdf0c);
  pcVar3 = *(char **)(param_1 + 0x5c);
  param_1 = *(int *)(param_1 + 0x54) + *(int *)(param_1 + 0x50);
  if (0 < param_1) {
    do {
      uVar1 = (uint)*pcVar3;
      iVar5 = (uVar1 ^ (int)uVar1 >> 0x1f) - ((int)uVar1 >> 0x1f);
      thunk_FUN_0042ebd0(s_draw__2i_vertices__alpha__i_004cdee8,uVar1,pcVar3[1]);
      iVar2 = iVar5;
      pcVar4 = pcVar3 + 2;
      if (0 < iVar5) {
        do {
          thunk_FUN_0042ebd0(s___vertex__4i__map__04X_004cdec8,*(undefined2 *)pcVar4,
                             *(undefined2 *)(pcVar4 + 2));
          iVar2 = iVar2 + -1;
          pcVar4 = pcVar4 + 4;
        } while (iVar2 != 0);
      }
      pcVar3 = pcVar3 + 2 + iVar5 * 4;
      param_1 = param_1 + -1;
    } while (param_1 != 0);
  }
  return;
}

