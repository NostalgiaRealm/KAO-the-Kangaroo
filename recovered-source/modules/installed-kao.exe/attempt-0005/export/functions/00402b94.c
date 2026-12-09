/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402b94 thunk_FUN_004ad790
 * Signature and identifiers may be inferred. Body: 00402b94-00402b98
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void thunk_FUN_004ad790(void)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint *puVar7;
  int iVar8;
  uint uVar9;
  undefined4 *puVar10;
  uint *puVar11;
  undefined4 *puVar12;
  int iStack_1420;
  int iStack_141c;
  int iStack_1418;
  int iStack_1414;
  int iStack_1410;
  int iStack_140c;
  int iStack_1408;
  int iStack_1404;
  undefined1 auStack_1400 [1024];
  int aiStack_1000 [1023];
  undefined4 uStack_4;
  
  uStack_4 = 0x4ad79a;
  FUN_004b364e(auStack_1400,s_misc_WorldMap_WIN__s_tga_004dfff4,&DAT_004e00c4);
  thunk_FUN_004528e0(&iStack_1420,&iStack_140c,&iStack_1418,auStack_1400);
  if ((iStack_140c != 0x300) || (iStack_1418 != 0x240)) {
    thunk_FUN_0042ec60(s__s__must_be_Targa__ix_i_32bit__n_004dffc0,auStack_1400,0x300,0x240,
                       iStack_140c,iStack_1418);
  }
  iVar1 = iStack_1420;
  piVar2 = aiStack_1000 + 2;
  iVar4 = 0x100;
  do {
    iVar5 = 0;
    piVar2[-2] = 0x300;
    piVar2[-1] = 0;
    *piVar2 = 0x240;
    piVar2[1] = 0;
    piVar2 = piVar2 + 4;
    iVar4 = iVar4 + -1;
    iVar8 = iStack_1420;
  } while (iVar4 != 0);
  do {
    iVar4 = 0;
    do {
      uVar6 = (uint)*(byte *)(iVar8 + 3);
      if (iVar4 < aiStack_1000[uVar6 * 4]) {
        aiStack_1000[uVar6 * 4] = iVar4;
      }
      if (aiStack_1000[uVar6 * 4 + 1] < iVar4) {
        aiStack_1000[uVar6 * 4 + 1] = iVar4;
      }
      if (iVar5 < aiStack_1000[uVar6 * 4 + 2]) {
        aiStack_1000[uVar6 * 4 + 2] = iVar5;
      }
      if (aiStack_1000[uVar6 * 4 + 3] < iVar5) {
        aiStack_1000[uVar6 * 4 + 3] = iVar5;
      }
      iVar8 = iVar8 + 4;
      iVar4 = iVar4 + 1;
    } while (iVar4 < 0x300);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x240);
  iStack_140c = thunk_FUN_0049a380(DAT_00628c74 * DAT_00632c88 * 4,0x10e,
                                   s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
  thunk_FUN_004479d0(iStack_140c,DAT_00632c88,DAT_00628c74,iVar1,0,0x300,0x240);
  thunk_FUN_0049a740(iVar1,0x110,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
  FUN_004b364e(auStack_1400,s_misc_WorldMap_WIN__s_tga_004dfff4,&DAT_004e008c);
  thunk_FUN_004528e0(&iStack_141c,&iStack_1418,&iStack_1420,auStack_1400);
  if ((iStack_1418 != 0x300) || (iStack_1420 != 0x240)) {
    thunk_FUN_0042ec60(s__s__must_be_Targa__ix_i_32bit__n_004dffc0,auStack_1400,0x300,0x240,
                       iStack_1418,iStack_1420);
  }
  iStack_1418 = thunk_FUN_0049a380(DAT_00628c74 * DAT_00632c88 * 4,0x113,
                                   s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
  iVar1 = iStack_141c;
  thunk_FUN_004479d0(iStack_1418,DAT_00632c88,DAT_00628c74,iStack_141c,0,0x300,0x240);
  thunk_FUN_0049a740(iVar1,0x115,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
  FUN_004b364e(auStack_1400,s_misc_WorldMap_WIN__s_tga_004dfff4,&DAT_004e0088);
  thunk_FUN_004528e0(&iStack_1414,&iStack_1420,&iStack_141c,auStack_1400);
  if ((iStack_1420 != 0x300) || (iStack_141c != 0x240)) {
    thunk_FUN_0042ec60(s__s__must_be_Targa__ix_i_32bit__n_004dffc0,auStack_1400,0x300,0x240,
                       iStack_1420,iStack_141c);
  }
  iStack_1420 = thunk_FUN_0049a380(DAT_00628c74 * DAT_00632c88 * 4,0x118,
                                   s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
  iVar1 = iStack_1414;
  thunk_FUN_004479d0(iStack_1420,DAT_00632c88,DAT_00628c74,iStack_1414,0,0x300,0x240);
  thunk_FUN_0049a740(iVar1,0x11a,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
  puVar7 = (uint *)(aiStack_1000 + 5);
  iStack_141c = 0xff;
  do {
    if ((int)puVar7[-1] <= (int)*puVar7) {
      if ((int)puVar7[1] <= (int)puVar7[2]) {
        puVar7[-1] = (uint)(((longlong)(int)puVar7[-1] * (longlong)DAT_00632c88 & 0xffffffffU) /
                           0x300);
        *puVar7 = ((*puVar7 + 1) * DAT_00632c88 - 1) / 0x300;
        puVar7[1] = (uint)(((longlong)(int)puVar7[1] * (longlong)DAT_00628c74 & 0xffffffffU) / 0x240
                          );
        uVar6 = ((puVar7[2] + 1) * DAT_00628c74 - 1) / 0x240;
        puVar7[2] = uVar6;
        uVar9 = (*puVar7 - puVar7[-1]) + 1;
        iStack_1404 = (uVar6 - puVar7[1]) + 1;
        if (DAT_006473c0 == 0x1f) {
          thunk_FUN_0042ec60(s_WorldMap__Too_many_pictures__Max_004e005c,0x1f);
        }
        iVar1 = DAT_006473c0;
        iVar8 = DAT_006473c0 * 0x110;
        puVar11 = (uint *)(&DAT_00645250 + iVar8);
        for (iVar4 = 0x44; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar11 = 0;
          puVar11 = puVar11 + 1;
        }
        iVar4 = iStack_1404 * uVar9 * 4;
        uVar3 = thunk_FUN_0049a380(iVar4,0x131,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
        (&DAT_00645268)[iVar1 * 0x44] = uVar3;
        uVar3 = thunk_FUN_0049a380(iVar4,0x132,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
        (&DAT_0064526c)[iVar1 * 0x44] = uVar3;
        uVar3 = thunk_FUN_0049a380(iVar4,0x133,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
        *(undefined4 *)(&DAT_00645270 + iVar8) = uVar3;
        *(undefined4 *)(&DAT_00645260 + iVar8) = 1;
        *(uint *)(&DAT_00645250 + iVar8) = puVar7[-1];
        *(uint *)(&DAT_00645254 + iVar8) = puVar7[1];
        *(uint *)(&DAT_00645258 + iVar8) = uVar9;
        *(int *)(&DAT_0064525c + iVar8) = iStack_1404;
        (&DAT_00645264)[iVar1 * 0x44] = 0;
        iStack_1414 = 0;
        if (0 < iStack_1404) {
          iStack_1410 = uVar9 * 4;
          iStack_1408 = 0;
          do {
            iVar4 = (puVar7[1] + iStack_1414) * DAT_00632c88 + puVar7[-1];
            puVar10 = (undefined4 *)(iStack_1418 + iVar4 * 4);
            puVar12 = (undefined4 *)(iStack_1408 + (&DAT_00645268)[iVar1 * 0x44]);
            for (uVar6 = uVar9 & 0x3fffffff; uVar6 != 0; uVar6 = uVar6 - 1) {
              *puVar12 = *puVar10;
              puVar10 = puVar10 + 1;
              puVar12 = puVar12 + 1;
            }
            for (iVar5 = 0; iVar5 != 0; iVar5 = iVar5 + -1) {
              *(undefined1 *)puVar12 = *(undefined1 *)puVar10;
              puVar10 = (undefined4 *)((int)puVar10 + 1);
              puVar12 = (undefined4 *)((int)puVar12 + 1);
            }
            puVar10 = (undefined4 *)(iStack_140c + iVar4 * 4);
            puVar12 = (undefined4 *)((&DAT_0064526c)[iVar1 * 0x44] + iStack_1408);
            for (uVar6 = uVar9 & 0x3fffffff; uVar6 != 0; uVar6 = uVar6 - 1) {
              *puVar12 = *puVar10;
              puVar10 = puVar10 + 1;
              puVar12 = puVar12 + 1;
            }
            for (iVar5 = 0; iVar5 != 0; iVar5 = iVar5 + -1) {
              *(undefined1 *)puVar12 = *(undefined1 *)puVar10;
              puVar10 = (undefined4 *)((int)puVar10 + 1);
              puVar12 = (undefined4 *)((int)puVar12 + 1);
            }
            puVar10 = (undefined4 *)(iStack_1420 + iVar4 * 4);
            puVar12 = (undefined4 *)(iStack_1408 + *(int *)(&DAT_00645270 + iVar8));
            for (uVar6 = uVar9 & 0x3fffffff; uVar6 != 0; uVar6 = uVar6 - 1) {
              *puVar12 = *puVar10;
              puVar10 = puVar10 + 1;
              puVar12 = puVar12 + 1;
            }
            for (iVar4 = 0; iVar4 != 0; iVar4 = iVar4 + -1) {
              *(undefined1 *)puVar12 = *(undefined1 *)puVar10;
              puVar10 = (undefined4 *)((int)puVar10 + 1);
              puVar12 = (undefined4 *)((int)puVar12 + 1);
            }
            iStack_1414 = iStack_1414 + 1;
            iStack_1408 = iStack_1408 + iStack_1410;
          } while (iStack_1414 < iStack_1404);
        }
        DAT_006473c0 = DAT_006473c0 + 1;
      }
    }
    puVar7 = puVar7 + 4;
    iStack_141c = iStack_141c + -1;
  } while (iStack_141c != 0);
  if (DAT_006473c0 == 0) {
    thunk_FUN_0042ec60(s_WorldMap__No_alpha_channel__004e0038);
  }
  if (DAT_006473c0 != 0x1f) {
    thunk_FUN_0042ec60(s_WorldMap__NumMapPictures___i__004e0014,0x1f);
  }
  thunk_FUN_0049a740(iStack_1420,0x151,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
  thunk_FUN_0049a740(iStack_1418,0x152,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
  DAT_00645264 = 1;
  DAT_006473c8 = iStack_140c;
  return;
}

