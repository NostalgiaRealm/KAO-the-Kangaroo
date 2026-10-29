/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004012cb thunk_FUN_00415940
 * Signature and identifiers may be inferred. Body: 004012cb-004012cf
 * Decompiler message: 
 */

void thunk_FUN_00415940(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  if (0 < *(int *)(param_1 + 0x3c)) {
    iVar2 = 0;
    do {
      iVar4 = *(int *)(param_1 + 0x40) + iVar2;
      iVar1 = *(int *)(iVar4 + 0x2c);
      if (iVar1 != 0) {
        thunk_FUN_0049a740(iVar1,0xa88,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
        *(undefined4 *)(iVar4 + 0x2c) = 0;
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 0x60;
    } while (iVar3 < *(int *)(param_1 + 0x3c));
  }
  thunk_FUN_0049a740(*(undefined4 *)(param_1 + 0x38),0xa8c,
                     s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  thunk_FUN_0049a740(*(undefined4 *)(param_1 + 0x40),0xa8d,
                     s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  if (*(int *)(param_1 + 0x44) != 0) {
    thunk_FUN_0049a740(*(int *)(param_1 + 0x44),0xa8e,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  }
  if (*(int *)(param_1 + 0x48) != 0) {
    thunk_FUN_0049a740(*(int *)(param_1 + 0x48),0xa8f,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  }
  thunk_FUN_0049a740(*(undefined4 *)(param_1 + 0x4c),0xa90,
                     s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  thunk_FUN_0049a740(*(undefined4 *)(param_1 + 0x5c),0xa91,
                     s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  thunk_FUN_0049a740(*(undefined4 *)(param_1 + 0x10),0xa92,
                     s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  if (*(int *)(param_1 + 0x18) != 0) {
    thunk_FUN_0049a740(*(int *)(param_1 + 0x18),0xa93,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  }
  thunk_FUN_0049a740(*(undefined4 *)(param_1 + 0x24),0xa95,
                     s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  thunk_FUN_0049a740(*(undefined4 *)(param_1 + 0x1c),0xa96,
                     s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  thunk_FUN_0049a740(*(undefined4 *)(param_1 + 0x88),0xa97,
                     s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
  return;
}

