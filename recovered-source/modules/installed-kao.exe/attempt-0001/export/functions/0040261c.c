/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040261c thunk_FUN_00456ef0
 * Signature and identifiers may be inferred. Body: 0040261c-00402620
 * Decompiler message: 
 */

void thunk_FUN_00456ef0(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  uint uVar6;
  int iStack_4;
  
  uVar6 = 0;
  if (DAT_00635798 != 0) {
    iVar3 = 0;
    do {
      if (*(int *)(DAT_00635794 + iVar3 + 0x1a8) != 0) {
        thunk_FUN_004ab9e0(DAT_00635794 + iVar3,1);
      }
      uVar6 = uVar6 + 1;
      iVar3 = iVar3 + 0x200;
    } while (uVar6 < DAT_00635798);
  }
  uVar6 = 0;
  if (DAT_00635758 != 0) {
    iVar3 = 0;
    do {
      if (*(int *)(iVar3 + 0x44 + DAT_0063575c) != 0) {
        thunk_FUN_004abaa0(iVar3 + DAT_0063575c,1);
      }
      uVar6 = uVar6 + 1;
      iVar3 = iVar3 + 0x4c;
    } while (uVar6 < DAT_00635758);
  }
  uVar6 = 0;
  iVar3 = DAT_00635728;
  if (DAT_0063572c != 0) {
    iVar4 = 0;
    do {
      if ((*(byte *)(iVar4 + 0xe + iVar3) & 1) != 0) {
        thunk_FUN_0049a740(*(undefined4 *)(iVar4 + 0x18 + iVar3),0xb8,
                           s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
        iVar3 = DAT_00635728;
      }
      uVar6 = uVar6 + 1;
      iVar4 = iVar4 + 0x24;
    } while (uVar6 < DAT_0063572c);
  }
  if (iVar3 != 0) {
    thunk_FUN_0049a740(iVar3,0x4be,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  }
  if (DAT_00635790 != 0) {
    thunk_FUN_0049a740(DAT_00635790,0x4bf,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  }
  uVar6 = 0;
  if (DAT_00635750 != 0) {
    iVar3 = 0;
    do {
      uVar6 = uVar6 + 1;
      *(undefined4 *)(iVar3 + 0x1c8 + DAT_00635754) = 0;
      iVar3 = iVar3 + 0x200;
    } while (uVar6 < DAT_00635750);
  }
  FUN_00457570(DAT_0063574c,DAT_00635748,1);
  FUN_00457570(DAT_0063573c,DAT_00635738,0);
  FUN_00457570(DAT_00635744,DAT_00635740,1);
  FUN_00457570(DAT_00635754,DAT_00635750,0);
  uVar6 = 0;
  if (DAT_0063577c != 0) {
    iVar3 = 0;
    do {
      iVar1 = *(int *)(iVar3 + 0xe4 + DAT_00635778);
      iVar4 = iVar3 + DAT_00635778;
      if (iVar1 != 0) {
        thunk_FUN_0045aa70(iVar1);
        thunk_FUN_0049a740(*(undefined4 *)(iVar4 + 0xe4),0x4a3,
                           s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      }
      thunk_FUN_00415940(iVar4);
      thunk_FUN_0049a740(*(undefined4 *)(iVar4 + 0xc0),0x4a6,
                         s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a740(*(undefined4 *)(iVar4 + 0x100),0x4a7,
                         s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      uVar6 = uVar6 + 1;
      iVar3 = iVar3 + 0x104;
    } while (uVar6 < DAT_0063577c);
  }
  if (DAT_00635778 != 0) {
    thunk_FUN_0049a740(DAT_00635778,0x4a9,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  }
  if (DAT_00635794 != 0) {
    thunk_FUN_0049a740(DAT_00635794,0x4ca,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  }
  if (DAT_00635760 != 0) {
    piVar2 = (int *)(DAT_00635764 + 0x2c);
    iStack_4 = DAT_00635760;
    do {
      iVar3 = *piVar2;
      if (iVar3 != 0) {
        iVar4 = piVar2[1];
        puVar5 = (undefined4 *)(iVar4 + 0x54);
        do {
          thunk_FUN_0049a740(puVar5[-2],0x460,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(*puVar5,0x461,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(puVar5[2],0x462,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(puVar5[4],0x463,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(puVar5[6],0x465,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(puVar5[8],0x466,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          puVar5 = puVar5 + 0x1f;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
        thunk_FUN_0049a740(iVar4,0x46a,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      }
      piVar2 = piVar2 + 0x28;
      iStack_4 = iStack_4 + -1;
    } while (iStack_4 != 0);
  }
  if (DAT_00635768 != 0) {
    piVar2 = (int *)(DAT_0063576c + 0x2c);
    iStack_4 = DAT_00635768;
    do {
      iVar3 = *piVar2;
      if (iVar3 != 0) {
        iVar4 = piVar2[1];
        puVar5 = (undefined4 *)(iVar4 + 0x54);
        do {
          thunk_FUN_0049a740(puVar5[-2],0x460,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(*puVar5,0x461,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(puVar5[2],0x462,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(puVar5[4],0x463,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(puVar5[6],0x465,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(puVar5[8],0x466,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          puVar5 = puVar5 + 0x1f;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
        thunk_FUN_0049a740(iVar4,0x46a,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      }
      piVar2 = piVar2 + 0x28;
      iStack_4 = iStack_4 + -1;
    } while (iStack_4 != 0);
  }
  if (DAT_00635770 != 0) {
    piVar2 = (int *)(DAT_00635774 + 0x2c);
    iStack_4 = DAT_00635770;
    do {
      iVar3 = *piVar2;
      if (iVar3 != 0) {
        iVar4 = piVar2[1];
        puVar5 = (undefined4 *)(iVar4 + 0x54);
        do {
          thunk_FUN_0049a740(puVar5[-2],0x460,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(*puVar5,0x461,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(puVar5[2],0x462,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(puVar5[4],0x463,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(puVar5[6],0x465,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          thunk_FUN_0049a740(puVar5[8],0x466,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          puVar5 = puVar5 + 0x1f;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
        thunk_FUN_0049a740(iVar4,0x46a,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      }
      piVar2 = piVar2 + 0x28;
      iStack_4 = iStack_4 + -1;
    } while (iStack_4 != 0);
  }
  thunk_FUN_0049a740(DAT_0063579c,0x4cf,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  if (DAT_006357a4 != 0) {
    thunk_FUN_0049a740(DAT_006357a4,0x4d1,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  }
  if (DAT_0063575c != 0) {
    thunk_FUN_0049a740(DAT_0063575c,0x4d2,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  }
  if (DAT_00635788 != 0) {
    thunk_FUN_0049a740(DAT_00635788,0x4d3,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  }
  DAT_006357ac = 0;
  puVar5 = &DAT_00635728;
  for (iVar3 = 0x21; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  puVar5 = &DAT_0063d4b0;
  for (iVar3 = 0x1400; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  return;
}

