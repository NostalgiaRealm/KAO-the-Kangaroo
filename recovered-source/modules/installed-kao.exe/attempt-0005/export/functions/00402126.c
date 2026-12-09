/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402126 thunk_FUN_00458080
 * Signature and identifiers may be inferred. Body: 00402126-0040212a
 * Decompiler message: 
 */

void thunk_FUN_00458080(void)

{
  uint *puVar1;
  char cVar2;
  char *pcVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  uint uVar13;
  undefined4 *puVar14;
  char acStack_34a [2];
  int iStack_348;
  uint *puStack_344;
  int iStack_340;
  undefined1 *puStack_33c;
  int iStack_338;
  int iStack_334;
  int iStack_330;
  undefined4 *puStack_32c;
  undefined4 uStack_328;
  undefined4 uStack_324;
  int iStack_320;
  undefined1 auStack_30c [256];
  char acStack_20c [33];
  char acStack_1eb [223];
  undefined1 auStack_10c [256];
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c5261;
  pvStack_c = ExceptionList;
  iVar9 = -1;
  pcVar3 = &DAT_004d5d54;
  do {
    if (iVar9 == 0) break;
    iVar9 = iVar9 + -1;
    cVar2 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar2 != '\0');
  ExceptionList = &pvStack_c;
  if (iVar9 != -0x3b) {
    ExceptionList = &pvStack_c;
    thunk_FUN_0042ec60(s_NUMMENUFONTS__strlen___004d5eb4);
  }
  if (DAT_004d5dac != '\0') {
    pcVar3 = acStack_20c;
    for (iVar9 = 0x40; iVar9 != 0; iVar9 = iVar9 + -1) {
      pcVar3[0] = '\0';
      pcVar3[1] = '\0';
      pcVar3[2] = '\0';
      pcVar3[3] = '\0';
      pcVar3 = pcVar3 + 4;
    }
    DAT_004d5dac = '\0';
    thunk_FUN_00474110(acStack_20c,&DAT_004d2e18);
    iVar9 = 0;
    uVar13 = 0x21;
    do {
      if ((uVar13 != 0x7c) && (acStack_20c[uVar13] != '\0')) {
        cVar2 = FUN_004b4ce5(uVar13 & 0xff);
        pcVar3 = _strchr(&DAT_004d5d54,(int)cVar2);
        if (pcVar3 == (char *)0x0) {
          if (0xb < iVar9) {
            thunk_FUN_0042ec60(s_Too_many_fonts_for_localization__004d5e8c);
          }
          s______________004d5d80[iVar9] = cVar2;
          iVar9 = iVar9 + 1;
        }
      }
      uVar13 = uVar13 + 1;
    } while ((int)uVar13 < 0x100);
  }
  iVar9 = 0;
  uStack_328 = 0;
  uStack_324 = 0;
  iStack_320 = 0;
  uStack_4 = 1;
  thunk_FUN_004737d0(s_misc_FontsTGA_char_mappings_def_004d5e64,1,0,1,1);
  uStack_4 = 2;
  puVar4 = (undefined4 *)
           thunk_FUN_0049a380(0x40000,0xb1,s_C__Tate_Tatuator_denis_asrc_menu_004d5e38);
  puVar14 = &DAT_0055ab3c;
  for (iVar10 = 0x39; iVar10 != 0; iVar10 = iVar10 + -1) {
    *puVar14 = 0;
    puVar14 = puVar14 + 1;
  }
  iStack_340 = 0;
  iStack_338 = 0;
  puStack_344 = &DAT_0055ab3c;
  puStack_32c = puVar4;
  do {
    cVar2 = (&DAT_004d5d54)[iStack_338];
    if (cVar2 == ' ') {
      *puStack_344 = 0xe;
    }
    else {
      acStack_34a[0] = '\0';
      acStack_34a[1] = 0;
      if (cVar2 != '|') {
        acStack_34a[0] = cVar2;
        FUN_004b364e(auStack_30c,&DAT_004d5e34,(int)cVar2);
        thunk_FUN_00473140(acStack_34a,auStack_30c);
        FUN_004b364e(auStack_10c,s_misc_FontsTGA__s_tga_004d5e18,auStack_30c);
        thunk_FUN_004528e0(&puStack_33c,&iStack_334,&iStack_330,auStack_10c);
        if ((iStack_334 != 0x30) || (iStack_330 != 0x30)) {
          thunk_FUN_0042ec60(s__s__Wrong_menu_font_bitmap_size__004d5de8,auStack_10c,iStack_334,
                             iStack_330);
        }
        if (iVar9 == 0) {
          puVar14 = puVar4;
          for (iVar10 = 0x10000; iVar10 != 0; iVar10 = iVar10 + -1) {
            *puVar14 = 0;
            puVar14 = puVar14 + 1;
          }
        }
        uVar13 = 0x30;
        iStack_348 = 0x30;
        puVar12 = puStack_33c;
        do {
          uVar5 = 0;
          do {
            if ((puVar12[3] != '\0') && (uVar5 < uVar13)) {
              uVar13 = uVar5;
            }
            puVar12 = puVar12 + 4;
            uVar5 = uVar5 + 1;
          } while ((int)uVar5 < 0x30);
          iStack_348 = iStack_348 + -1;
        } while (iStack_348 != 0);
        puVar12 = (undefined1 *)((int)puVar4 + ((iVar9 / 5) * 0x100 + iVar9 % 5) * 0xc0 + 2);
        iStack_348 = 0x30;
        puVar7 = puStack_33c;
        do {
          puVar6 = puVar7 + uVar13 * 4;
          uVar5 = 0;
          puVar7 = puVar6;
          puVar11 = puVar12;
          if (-uVar13 != -0x30) {
            do {
              if ((puVar6[3] != '\0') && ((int)*puStack_344 < (int)uVar5)) {
                *puStack_344 = uVar5;
              }
              puVar7 = puVar6 + 4;
              puVar11[-2] = *puVar6;
              puVar11[-1] = puVar6[1];
              *puVar11 = puVar6[2];
              puVar11[1] = puVar6[3];
              uVar5 = uVar5 + 1;
              puVar6 = puVar7;
              puVar11 = puVar11 + 4;
              iVar9 = iStack_340;
            } while (uVar5 < -uVar13 + 0x30);
          }
          puVar12 = puVar12 + 0x400;
          iStack_348 = iStack_348 + -1;
        } while (iStack_348 != 0);
        thunk_FUN_0049a740(puStack_33c,0xe8,s_C__Tate_Tatuator_denis_asrc_menu_004d5e38);
        puVar4 = puStack_32c;
      }
      iVar9 = iVar9 + 1;
      iStack_340 = iVar9;
    }
    iVar10 = iStack_338;
    puVar1 = puStack_344;
    if ((iVar9 == 0x19) || (puStack_344 == (uint *)&DAT_0055ac18)) {
      uVar8 = (*DAT_005ccdb4)(0x100,0x100,puVar4,0,2,0);
      *(undefined4 *)(&DAT_0055ab24 + (iVar10 / 0x19) * 4) = uVar8;
      (*DAT_005ccdc4)(uVar8,1);
      iVar9 = 0;
      iStack_340 = 0;
    }
    puStack_344 = puVar1 + 1;
    iStack_338 = iVar10 + 1;
  } while ((int)puStack_344 < 0x55ac20);
  thunk_FUN_0049a740(puVar4,0xf7,s_C__Tate_Tatuator_denis_asrc_menu_004d5e38);
  uStack_4 = 3;
  thunk_FUN_00473bd0();
  uStack_4 = 0xffffffff;
  if (iStack_320 != 0) {
    iVar9 = iStack_320 + -4;
    FUN_004b3526(iStack_320,0x10,*(undefined4 *)(iStack_320 + -4),thunk_FUN_0040e270);
    thunk_FUN_0049a740(iVar9,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
  }
  ExceptionList = pvStack_c;
  return;
}

