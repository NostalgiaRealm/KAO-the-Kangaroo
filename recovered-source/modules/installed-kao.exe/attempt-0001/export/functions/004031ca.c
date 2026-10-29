/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004031ca thunk_FUN_004549c0
 * Signature and identifiers may be inferred. Body: 004031ca-004031ce
 * Decompiler message: 
 */

void thunk_FUN_004549c0(undefined4 param_1)

{
  char *pcVar1;
  char *_Source;
  byte bVar2;
  byte bVar3;
  undefined *puVar4;
  undefined4 uVar5;
  byte *pbVar6;
  undefined4 uVar7;
  int iVar8;
  byte bVar9;
  int iVar10;
  byte *pbVar11;
  undefined4 *puVar12;
  uint uVar13;
  bool bVar14;
  uint uStack_834;
  int iStack_830;
  uint uStack_82c;
  undefined1 uStack_828;
  byte abStack_824 [8];
  undefined2 uStack_81c;
  undefined2 uStack_81a;
  char cStack_818;
  byte bStack_817;
  uint uStack_814;
  undefined4 uStack_810;
  char acStack_80c [4];
  int iStack_808;
  int iStack_804;
  undefined1 auStack_800 [1024];
  undefined1 auStack_400 [1024];
  
  iVar10 = 0;
  puVar4 = &DAT_004cfb58;
  if (DAT_00559c9c == 0) {
    puVar4 = &DAT_004cfb54;
  }
  FUN_004b364e(auStack_800,s_world__s_map__s_bin_004d59ec,param_1,puVar4);
  uVar5 = thunk_FUN_0049ac00(auStack_800,1,0x429,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  puVar12 = &DAT_00635728;
  for (iVar8 = 0x21; iVar8 != 0; iVar8 = iVar8 + -1) {
    *puVar12 = 0;
    puVar12 = puVar12 + 1;
  }
  thunk_FUN_0049a830(&iStack_808,8,uVar5,0x430,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  if (iStack_808 != DAT_004d59e4) {
    thunk_FUN_0042ec60(s__s__invalid_main_map_magic__004d59c0,auStack_800);
  }
  if (iStack_804 != 0x46) {
    thunk_FUN_0042ec60(s__s__wrong_file_version__i__004d59a0,auStack_800,iStack_804);
  }
  thunk_FUN_0049a830(&iStack_830,8,uVar5,0x3d3,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  iVar8 = _strncmp((char *)&iStack_830,&DAT_004d5998,4);
  if (iVar8 != 0) {
    thunk_FUN_0042ec60(s__s__invalid_texnames_magic__004d5974,auStack_800);
  }
  DAT_0063572c = uStack_82c;
  DAT_00635728 = thunk_FUN_0049a540(uStack_82c * 0x24,0x3d8,
                                    s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  uStack_814 = 0;
  if (DAT_0063572c != 0) {
    do {
      pcVar1 = (char *)(DAT_00635728 + iVar10);
      thunk_FUN_0049a830(abStack_824,0x10,uVar5,0x3dd,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      if (2 < bStack_817) {
        thunk_FUN_0042ec60(s__s__unknown_tex_type__004d5958,auStack_800);
      }
      pbVar11 = &DAT_004d5950;
      *(undefined2 *)(pcVar1 + 8) = uStack_81c;
      *(undefined2 *)(pcVar1 + 10) = uStack_81a;
      pcVar1[0xc] = cStack_818;
      pcVar1[0xd] = bStack_817;
      bVar3 = (bStack_817 == 1 ^ pcVar1[0xe]) & 1U ^ pcVar1[0xe];
      pcVar1[0xe] = bVar3;
      bVar9 = (bStack_817 == 2) << 1;
      pbVar6 = abStack_824;
      pcVar1[0xe] = bVar9 | bVar3 & 0xfd;
      do {
        bVar2 = *pbVar6;
        bVar14 = bVar2 < *pbVar11;
        if (bVar2 != *pbVar11) {
LAB_00454ba9:
          iVar8 = (1 - (uint)bVar14) - (uint)(bVar14 != 0);
          goto LAB_00454bae;
        }
        if (bVar2 == 0) break;
        bVar2 = pbVar6[1];
        bVar14 = bVar2 < pbVar11[1];
        if (bVar2 != pbVar11[1]) goto LAB_00454ba9;
        pbVar6 = pbVar6 + 2;
        pbVar11 = pbVar11 + 2;
      } while (bVar2 != 0);
      iVar8 = 0;
LAB_00454bae:
      if (iVar8 == 0) {
LAB_00454c60:
        uStack_810 = 1;
      }
      else {
        pbVar11 = &DAT_004d5948;
        pbVar6 = abStack_824;
        do {
          bVar2 = *pbVar6;
          bVar14 = bVar2 < *pbVar11;
          if (bVar2 != *pbVar11) {
LAB_00454be3:
            iVar8 = (1 - (uint)bVar14) - (uint)(bVar14 != 0);
            goto LAB_00454be8;
          }
          if (bVar2 == 0) break;
          bVar2 = pbVar6[1];
          bVar14 = bVar2 < pbVar11[1];
          if (bVar2 != pbVar11[1]) goto LAB_00454be3;
          pbVar6 = pbVar6 + 2;
          pbVar11 = pbVar11 + 2;
        } while (bVar2 != 0);
        iVar8 = 0;
LAB_00454be8:
        if (iVar8 == 0) goto LAB_00454c60;
        pbVar11 = &DAT_004d5940;
        pbVar6 = abStack_824;
        do {
          bVar2 = *pbVar6;
          bVar14 = bVar2 < *pbVar11;
          if (bVar2 != *pbVar11) {
LAB_00454c19:
            iVar8 = (1 - (uint)bVar14) - (uint)(bVar14 != 0);
            goto LAB_00454c1e;
          }
          if (bVar2 == 0) break;
          bVar2 = pbVar6[1];
          bVar14 = bVar2 < pbVar11[1];
          if (bVar2 != pbVar11[1]) goto LAB_00454c19;
          pbVar6 = pbVar6 + 2;
          pbVar11 = pbVar11 + 2;
        } while (bVar2 != 0);
        iVar8 = 0;
LAB_00454c1e:
        if (iVar8 == 0) goto LAB_00454c60;
        pbVar11 = &DAT_004d5938;
        pbVar6 = abStack_824;
        do {
          bVar2 = *pbVar6;
          bVar14 = bVar2 < *pbVar11;
          if (bVar2 != *pbVar11) {
LAB_00454c4f:
            iVar8 = (1 - (uint)bVar14) - (uint)(bVar14 != 0);
            goto LAB_00454c54;
          }
          if (bVar2 == 0) break;
          bVar2 = pbVar6[1];
          bVar14 = bVar2 < pbVar11[1];
          if (bVar2 != pbVar11[1]) goto LAB_00454c4f;
          pbVar6 = pbVar6 + 2;
          pbVar11 = pbVar11 + 2;
        } while (bVar2 != 0);
        iVar8 = 0;
LAB_00454c54:
        uStack_810 = 0;
        if (iVar8 == 0) goto LAB_00454c60;
      }
      pcVar1[0xe] = bVar9 | bVar3 & 0xf9;
      _strncpy(pcVar1,(char *)abStack_824,8);
      uStack_814 = uStack_814 + 1;
      iVar10 = iVar10 + 0x24;
    } while (uStack_814 < DAT_0063572c);
  }
  thunk_FUN_0049a830(&iStack_830,8,uVar5,0x3f1,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  if (iStack_830 != DAT_004d5930) {
    thunk_FUN_0042ec60(s__s__LoadWSamples____invalid_samp_004d58fc,auStack_800);
  }
  DAT_006357a8 = uStack_82c;
  DAT_006357a4 = thunk_FUN_0049a540(uStack_82c << 4,0x3f6,
                                    s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  uVar13 = 0;
  if (DAT_006357a8 != 0) {
    iVar10 = 0;
    do {
      iVar8 = DAT_006357a4 + iVar10;
      thunk_FUN_0049a830(iVar8,0xc,uVar5,0x3fa,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      uVar7 = thunk_FUN_0049e5c0(iVar8,1);
      *(undefined4 *)(iVar8 + 0xc) = uVar7;
      uVar13 = uVar13 + 1;
      iVar10 = iVar10 + 0x10;
    } while (uVar13 < DAT_006357a8);
  }
  iVar10 = 0;
  uStack_834 = 0;
  if (DAT_0063572c != 0) {
    do {
      _Source = (char *)(DAT_00635728 + iVar10);
      pcVar1 = _Source + 0x18;
      pcVar1[0] = '\0';
      pcVar1[1] = '\0';
      pcVar1[2] = '\0';
      pcVar1[3] = '\0';
      _strncpy((char *)&iStack_830,_Source,8);
      uStack_828 = 0;
      bVar3 = _Source[0xe];
      _Source[0xe] = bVar3 & 0xf7;
      if ((bVar3 & 2) == 0) {
        _Source[0x14] = -1;
        _Source[0x15] = -1;
        _Source[0x16] = -1;
        _Source[0x17] = -1;
        if ((bVar3 & 1) == 0) {
          FUN_004b364e(auStack_400,s__s_s_tga_004d51e4,s_world_textures_8BIT__004d52ec,&iStack_830);
          iVar8 = thunk_FUN_0049b240(auStack_400);
          if (iVar8 == 0) {
            uVar7 = thunk_FUN_00453440(&iStack_830,s_world_textures_8BIT__004d52ec,
                                       _Source[0xc] != '\0',0,1);
            *(undefined4 *)(_Source + 0x10) = uVar7;
          }
          else {
            uVar7 = thunk_FUN_00453440(&iStack_830,s_world_textures_8BIT__004d52ec,2,3,1);
            *(undefined4 *)(_Source + 0x10) = uVar7;
            _Source[0xe] = _Source[0xe] | 8;
            thunk_FUN_0042ebd0(s_Texture__s_uses_RGBA_mode_004d58dc,auStack_400);
          }
        }
        else {
          thunk_FUN_00454590(pcVar1,s_world_textures_8BIT__004d52ec,&iStack_830,_Source[0xc],1,1);
        }
      }
      else {
        _Source[0xc] = '\0';
        uVar7 = thunk_FUN_00494050(&iStack_830);
        *(undefined4 *)(_Source + 0x14) = uVar7;
        uVar7 = thunk_FUN_00494020(uVar7);
        *(undefined4 *)(_Source + 0x10) = uVar7;
      }
      uStack_834 = uStack_834 + 1;
      iVar10 = iVar10 + 0x24;
    } while (uStack_834 < DAT_0063572c);
  }
  FUN_004554c0(uVar5,auStack_800);
  FUN_004568f0(uVar5,auStack_800);
  FUN_00456be0(uVar5,auStack_800);
  FUN_00455200(uVar5,auStack_800);
  FUN_004550d0(uVar5,auStack_800);
  thunk_FUN_0049a830(acStack_80c,4,uVar5,0x43e,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  iVar10 = _strncmp(acStack_80c,&DAT_004d58d4,4);
  if (iVar10 != 0) {
    thunk_FUN_0042ec60(s__s__invalid_fini_magic_004d58b8,auStack_800);
  }
  thunk_FUN_0049aa80(uVar5,0x443,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  iVar10 = 0;
  uVar13 = 0;
  DAT_00635730 = 0;
  if (DAT_00635738 != 0) {
    do {
      thunk_FUN_00454970(*(undefined4 *)(iVar10 + 0x4c + DAT_0063573c),
                         *(undefined4 *)(iVar10 + 0x58 + DAT_0063573c),
                         *(undefined4 *)(iVar10 + 0x38 + DAT_0063573c));
      uVar13 = uVar13 + 1;
      iVar10 = iVar10 + 0x200;
    } while (uVar13 < DAT_00635738);
  }
  return;
}

