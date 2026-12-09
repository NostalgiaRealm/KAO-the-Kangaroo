/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401082 thunk_FUN_0049ba70
 * Signature and identifiers may be inferred. Body: 00401082-00401086
 * Decompiler message: 
 */

void thunk_FUN_0049ba70(void)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  int *piVar4;
  uint uVar5;
  uint uVar6;
  
  iVar1 = DAT_005cce50;
  if (DAT_005ccf34 != 0) {
    if (DAT_005cce50 == 0) {
      thunk_FUN_0042ec60(s__s__i___cannot_free_null_pointer_004dec08,
                         s_C__Tate_Tatuator_denis_asrc_safe_004def8c,0x1dd);
    }
    if (DAT_005cce40 != 0) {
      uVar5 = 0;
      if (DAT_005ccf38 != 0) {
        piVar3 = &DAT_005ccf20;
        do {
          if (*piVar3 == iVar1) break;
          uVar5 = uVar5 + 1;
          piVar3 = piVar3 + 4;
        } while (uVar5 < DAT_005ccf38);
      }
      uVar6 = DAT_005ccf38;
      if (uVar5 == DAT_005ccf38) {
        thunk_FUN_0042ec60(s__s__i___cannot_free_memory__not_i_004debc8,
                           s_C__Tate_Tatuator_denis_asrc_safe_004def8c,0x1dd);
        uVar6 = DAT_005ccf38;
      }
      DAT_005cce44 = DAT_005cce44 - (&DAT_005ccf24)[uVar5 * 4];
      DAT_005ccf38 = uVar6 - 1;
      (&DAT_005ccf20)[uVar5 * 4] = *(undefined4 *)(&DAT_005ccf10 + uVar6 * 0x10);
      (&DAT_005ccf24)[uVar5 * 4] = *(undefined4 *)(&DAT_005ccf14 + uVar6 * 0x10);
      (&DAT_005ccf28)[uVar5 * 4] = (&DAT_005ccf18)[uVar6 * 4];
      (&DAT_005ccf2c)[uVar5 * 4] = (&DAT_005ccf1c)[uVar6 * 4];
    }
    FUN_004b5353(iVar1);
    uVar5 = 0;
    if (DAT_005ccf34 != 0) {
      piVar3 = &DAT_005cce58;
      do {
        iVar1 = *piVar3;
        if (iVar1 == 0) {
          thunk_FUN_0042ec60(s__s__i___cannot_free_null_pointer_004dec08,
                             s_C__Tate_Tatuator_denis_asrc_safe_004def8c,0x1de);
        }
        if (DAT_005cce40 != 0) {
          uVar6 = 0;
          if (DAT_005ccf38 != 0) {
            piVar4 = &DAT_005ccf20;
            do {
              if (*piVar4 == iVar1) break;
              uVar6 = uVar6 + 1;
              piVar4 = piVar4 + 4;
            } while (uVar6 < DAT_005ccf38);
          }
          uVar2 = DAT_005ccf38;
          if (uVar6 == DAT_005ccf38) {
            thunk_FUN_0042ec60(s__s__i___cannot_free_memory__not_i_004debc8,
                               s_C__Tate_Tatuator_denis_asrc_safe_004def8c,0x1de);
            uVar2 = DAT_005ccf38;
          }
          DAT_005cce44 = DAT_005cce44 - (&DAT_005ccf24)[uVar6 * 4];
          DAT_005ccf38 = uVar2 - 1;
          (&DAT_005ccf20)[uVar6 * 4] = *(undefined4 *)(&DAT_005ccf10 + uVar2 * 0x10);
          (&DAT_005ccf24)[uVar6 * 4] = *(undefined4 *)(&DAT_005ccf14 + uVar2 * 0x10);
          (&DAT_005ccf28)[uVar6 * 4] = (&DAT_005ccf18)[uVar2 * 4];
          (&DAT_005ccf2c)[uVar6 * 4] = (&DAT_005ccf1c)[uVar2 * 4];
        }
        FUN_004b5353(iVar1);
        uVar5 = uVar5 + 1;
        piVar3 = piVar3 + 3;
      } while (uVar5 < DAT_005ccf34);
    }
    DAT_005ccf34 = 0;
  }
  return;
}

