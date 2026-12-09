/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401bb3 thunk_FUN_00496b10
 * Signature and identifiers may be inferred. Body: 00401bb3-00401bb7
 * Decompiler message: 
 */

void thunk_FUN_00496b10(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = 0;
  iVar4 = param_1 * 0x50;
  if (*(int *)(&DAT_005b4bf0 + iVar4) != 0) {
    iVar2 = 0;
    do {
      iVar3 = *(int *)(&DAT_005b4bf8 + iVar4) + iVar2;
      if ((*(byte *)(iVar3 + 0x21) & 2) == 0) {
        *(byte *)(iVar3 + 0x21) = *(byte *)(iVar3 + 0x21) & 0xfe | 2;
        thunk_FUN_0049a740(*(undefined4 *)(iVar3 + 0x18),0x1b2,
                           s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
        thunk_FUN_0049a740(*(undefined4 *)(iVar3 + 0x1c),0x1b3,
                           s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
        thunk_FUN_0049a740(*(undefined4 *)(iVar3 + 0x14),0x1b4,
                           s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
      }
      uVar1 = uVar1 + 1;
      iVar2 = iVar2 + 0x24;
    } while (uVar1 < *(uint *)(&DAT_005b4bf0 + iVar4));
  }
  thunk_FUN_0049a740((&DAT_005b4be0)[param_1 * 0x14],0x24d,
                     s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
  thunk_FUN_0049a740((&DAT_005b4bec)[param_1 * 0x14],0x24e,
                     s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
  thunk_FUN_0049a740(*(undefined4 *)(&DAT_005b4bf8 + iVar4),0x24f,
                     s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
  thunk_FUN_0049a740(*(undefined4 *)(&DAT_005b4c04 + iVar4),0x250,
                     s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
  (&DAT_005b4c24)[param_1 * 0x14] = 1;
  return;
}

