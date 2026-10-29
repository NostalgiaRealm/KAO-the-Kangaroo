/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004554c0 FUN_004554c0
 * Signature and identifiers may be inferred. Body: 004554c0-00455934
 * Decompiler message: 
 */

void FUN_004554c0(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int *piVar6;
  ushort *puVar7;
  int iVar8;
  int iVar9;
  char *pcVar10;
  char *pcVar11;
  int *piVar12;
  int iVar13;
  int iStack_c50;
  int iStack_c4c;
  uint uStack_c48;
  int iStack_c44;
  int iStack_c40;
  int local_c3c;
  uint local_c38;
  int local_c34;
  int local_c30;
  int local_c2c;
  int local_c28;
  char acStack_c24 [32];
  int iStack_c04;
  undefined1 auStack_c00 [1024];
  undefined1 auStack_800 [1024];
  undefined1 auStack_400 [1024];
  
  thunk_FUN_0049a830(&local_c3c,0x18,param_1,0x38f,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  if (local_c3c != DAT_004d5b94) {
    thunk_FUN_0042ec60(s__s__wobj_magic__004d5b80,param_2);
  }
  DAT_00635750 = local_c28;
  DAT_00635798 = local_c28 + local_c30 + local_c2c + local_c34;
  DAT_00635738 = local_c34;
  DAT_00635740 = local_c2c;
  DAT_00635748 = local_c30;
  DAT_0063577c = local_c38;
  DAT_0063573c = thunk_FUN_0049a540(DAT_00635798 * 0x200,0x39d,
                                    s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  DAT_0063574c = DAT_00635738 * 0x200 + DAT_0063573c;
  DAT_00635744 = DAT_00635748 * 0x200 + DAT_0063574c;
  DAT_00635754 = DAT_00635740 * 0x200 + DAT_00635744;
  DAT_00635794 = DAT_0063573c;
  DAT_00635778 = thunk_FUN_0049a540(DAT_0063577c * 0x104,0x2b8,
                                    s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  uStack_c48 = 0;
  if (DAT_0063577c != 0) {
    iStack_c4c = 0;
    do {
      piVar1 = (int *)(iStack_c4c + DAT_00635778);
      thunk_FUN_0049a830(acStack_c24,0x24,param_1,0x2c2,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814)
      ;
      uVar4 = 0xffffffff;
      pcVar10 = acStack_c24;
      do {
        pcVar11 = pcVar10;
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        pcVar11 = pcVar10 + 1;
        cVar2 = *pcVar10;
        pcVar10 = pcVar11;
      } while (cVar2 != '\0');
      uVar4 = ~uVar4;
      piVar6 = (int *)(pcVar11 + -uVar4);
      piVar12 = piVar1 + 0x31;
      for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
        *piVar12 = *piVar6;
        piVar6 = piVar6 + 1;
        piVar12 = piVar12 + 1;
      }
      for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(char *)piVar12 = (char)*piVar6;
        piVar6 = (int *)((int)piVar6 + 1);
        piVar12 = (int *)((int)piVar12 + 1);
      }
      FUN_004b364e(auStack_400,s_objects__s_output_bin_004d5b64,acStack_c24);
      FUN_004b364e(auStack_800,s_objects__s_texture_004d5b4c,acStack_c24);
      thunk_FUN_0040fb60(piVar1,auStack_400,auStack_800,0);
      thunk_FUN_0049a740(piVar1[6],0x2ca,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      piVar1[6] = 0;
      if (*piVar1 != iStack_c04) {
        thunk_FUN_0042ec60(s__s__max_mesh___s__has_invalid_ve_004d5b18,param_2,acStack_c24);
      }
      iVar3 = thunk_FUN_0049a540(piVar1[1] << 5,0x2cf,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      piVar1[0x30] = iVar3;
      if (piVar1[0xc] == 0) {
        iVar3 = 0;
      }
      else {
        iVar3 = thunk_FUN_0049a380(*piVar1 << 2,0x2d5,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
        iVar8 = 0;
        iVar9 = 0;
        if (0 < piVar1[0xf]) {
          iVar13 = 0;
          do {
            uVar4 = 0;
            if (*(int *)(iVar13 + piVar1[0x10]) != 0) {
              piVar6 = (int *)(iVar3 + iVar8 * 4);
              do {
                *piVar6 = iVar9;
                iVar8 = iVar8 + 1;
                piVar6 = piVar6 + 1;
                uVar4 = uVar4 + 1;
              } while (uVar4 < *(uint *)(iVar13 + piVar1[0x10]));
            }
            iVar9 = iVar9 + 1;
            iVar13 = iVar13 + 0x60;
          } while (iVar9 < piVar1[0xf]);
        }
      }
      iStack_c40 = 0;
      if (0 < piVar1[1]) {
        iStack_c44 = 0;
        iStack_c50 = 0;
        do {
          puVar7 = (ushort *)(iStack_c50 + piVar1[7]);
          iVar8 = iStack_c44 + piVar1[0x30];
          *(ushort *)(iVar8 + 0x10) = *puVar7;
          *(ushort *)(iVar8 + 0x12) = puVar7[4];
          *(ushort *)(iVar8 + 0x14) = puVar7[2];
          if ((puVar7[6] & 1) != 0) {
            *(byte *)(iVar8 + 0x18) = *(byte *)(iVar8 + 0x18) | 0x80;
          }
          if ((puVar7[6] & 4) != 0) {
            *(byte *)(iVar8 + 0x19) = *(byte *)(iVar8 + 0x19) | 0x40;
          }
          if (((iVar3 == 0) ||
              (iVar9 = *(int *)(iVar3 + (uint)*puVar7 * 4),
              iVar9 != *(int *)(iVar3 + (uint)puVar7[2] * 4))) ||
             (iVar9 != *(int *)(iVar3 + (uint)puVar7[4] * 4))) {
            *(undefined2 *)(iVar8 + 0x1a) = 0xffff;
          }
          else {
            *(short *)(iVar8 + 0x1a) = (short)iVar9;
          }
          iStack_c40 = iStack_c40 + 1;
          iStack_c44 = iStack_c44 + 0x20;
          iStack_c50 = iStack_c50 + 0x10;
        } while (iStack_c40 < piVar1[1]);
      }
      if (iVar3 != 0) {
        thunk_FUN_0049a740(iVar3,0x2f4,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      }
      FUN_00455f30(piVar1);
      FUN_004b364e(auStack_c00,s_objects__s_sound_def_004d5afc,acStack_c24);
      iVar3 = thunk_FUN_0049b240(auStack_c00);
      if (iVar3 == 0) {
LAB_00455880:
        piVar1[0x39] = 0;
      }
      else {
        iVar3 = thunk_FUN_0049a380(0x14,0x2fa,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
        piVar1[0x39] = iVar3;
        thunk_FUN_0045a660(iVar3,piVar1,s_objects__004d5af0,auStack_c00);
        if (*(int *)(piVar1[0x39] + 8) == 0) {
          thunk_FUN_0045aa70();
          thunk_FUN_0049a740(piVar1[0x39],0x2fe,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
          goto LAB_00455880;
        }
        thunk_FUN_0045a960(piVar1[0x39]);
      }
      uStack_c48 = uStack_c48 + 1;
      iStack_c4c = iStack_c4c + 0x104;
    } while (uStack_c48 < DAT_0063577c);
  }
  FUN_00455a60(DAT_0063573c,DAT_00635738,0,0,param_2,param_1);
  FUN_00455a60(DAT_0063574c,DAT_00635748,2,1,param_2,param_1);
  FUN_00455a60(DAT_00635744,DAT_00635740,1,1,param_2,param_1);
  FUN_004564b0(param_1,param_2);
  thunk_FUN_004a8310();
  thunk_FUN_004ad5c0();
  return;
}

