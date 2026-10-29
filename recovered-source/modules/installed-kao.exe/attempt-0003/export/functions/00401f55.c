/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401f55 thunk_FUN_0045c740
 * Signature and identifiers may be inferred. Body: 00401f55-00401f59
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void thunk_FUN_0045c740(undefined4 param_1)

{
  int *piVar1;
  float fVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  undefined4 *puVar14;
  undefined4 *puVar15;
  char *pcVar16;
  undefined4 *puVar17;
  float10 fVar18;
  undefined1 auStack_147c [24];
  undefined1 auStack_1464 [24];
  undefined1 auStack_144c [64];
  char acStack_140c [1024];
  undefined1 auStack_100c [1024];
  char acStack_c0c [1024];
  undefined1 auStack_80c [1024];
  undefined1 auStack_40c [1020];
  undefined4 uStack_10;
  void *pvStack_c;
  code *pcStack_8;
  uint uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c52e6;
  pvStack_c = ExceptionList;
  uStack_10 = 0x45c75f;
  DAT_00563d28 = 0;
  DAT_00563d1c = param_1;
  ExceptionList = &pvStack_c;
  FUN_004b364e(s_world_textures_8BIT__004d52ec,s_world__s_textures__004daa74);
  DAT_0055b2d0 = 0;
  FUN_004b364e(auStack_80c,s_world__s_order_def_004daa5c);
  thunk_FUN_004a4870(auStack_80c,0,1);
  iVar13 = 0;
  uStack_4 = 0;
  cVar3 = thunk_FUN_004a4b30(acStack_140c,0x400);
  while (cVar3 != '\0') {
    if (0xf < DAT_0055b2d0) {
      thunk_FUN_004a4a50(auStack_147c);
    }
    pcVar4 = _strchr(acStack_140c,0x20);
    if (pcVar4 == (char *)0x0) {
      thunk_FUN_004a4a50(auStack_147c,s_fov_parse_error__004daa2c);
    }
    *pcVar4 = '\0';
    iVar5 = FUN_004b3395();
    while (iVar5 != 0) {
      iVar5 = FUN_004b3395();
    }
    fVar18 = (float10)FUN_004b4710();
    uVar8 = DAT_00563d1c;
    uVar12 = DAT_0055b2d0;
    if ((float10)10.0 <= fVar18) {
      if (fVar18 <= (float10)175.0) {
        fVar2 = (float)fVar18;
      }
      else {
        fVar2 = 175.0;
      }
    }
    else {
      fVar2 = 10.0;
    }
    iVar5 = DAT_0055b2d0 * 0x8a4;
    iVar11 = DAT_0055b2d0 * 0x229;
    FUN_004b364e(auStack_144c,s__s__s_004d30fc,DAT_00563d1c,acStack_140c);
    if (&DAT_0055b2d8 + iVar11 == &DAT_0055b2d8) {
      thunk_FUN_00451a30(auStack_144c,0,0);
    }
    else {
      FUN_004b364e(&DAT_0055a888,auStack_144c);
      thunk_FUN_004549c0(auStack_144c);
      thunk_FUN_00428ac0();
      thunk_FUN_00475260(auStack_144c);
    }
    (&DAT_0055bb78)[uVar12 * 0x229] = fVar2;
    (&DAT_0055bad8)[uVar12 * 0x229] = 0;
    FUN_004b364e(auStack_40c,s_world__s__s_scene_cut_004daa10,uVar8,acStack_140c);
    thunk_FUN_004a4870(auStack_40c,0,1);
    uStack_4 = CONCAT31(uStack_4._1_3_,1);
    cVar3 = thunk_FUN_004a4b30(acStack_c0c,0x400);
    while (cVar3 != '\0') {
      if (0x1ff < (uint)(&DAT_0055bad8)[uVar12 * 0x229]) {
        thunk_FUN_004a4a50(auStack_1464,s_too_many_objects__004da9f8);
      }
      piVar1 = &DAT_0055b2d8 + iVar11 + (&DAT_0055bad8)[uVar12 * 0x229];
      iVar6 = thunk_FUN_0049a380(0xe8,0x47);
      *piVar1 = iVar6;
      pcVar4 = _strchr(acStack_c0c,0x3a);
      if (pcVar4 == (char *)0x0) {
        thunk_FUN_004a4a50(auStack_1464,s_____expected__004da9b8);
      }
      *pcVar4 = '\0';
      pcVar4 = (char *)thunk_FUN_0042ef00();
      uVar9 = 0xffffffff;
      do {
        pcVar16 = pcVar4;
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        pcVar16 = pcVar4 + 1;
        cVar3 = *pcVar4;
        pcVar4 = pcVar16;
      } while (cVar3 != '\0');
      uVar9 = ~uVar9;
      pcVar4 = pcVar16 + -uVar9;
      pcVar16 = (char *)*piVar1;
      for (uVar10 = uVar9 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
        *(undefined4 *)pcVar16 = *(undefined4 *)pcVar4;
        pcVar4 = pcVar4 + 4;
        pcVar16 = pcVar16 + 4;
      }
      for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
        *pcVar16 = *pcVar4;
        pcVar4 = pcVar4 + 1;
        pcVar16 = pcVar16 + 1;
      }
      thunk_FUN_0042ef00(acStack_c0c);
      FUN_004b364e(auStack_100c,s_world__s__s__s_bin_004da9a0,uVar8,acStack_140c);
      thunk_FUN_0040fb60(*piVar1 + 0x20,auStack_100c,0,0);
      FUN_004b364e(auStack_100c,s_world__s_TEXTURES__004da988,uVar8);
      iVar6 = FUN_004b4765((int)*(char *)*piVar1);
      uVar7 = thunk_FUN_00453440(*piVar1,auStack_100c,iVar6 == 0x6b,0,1);
      *(undefined4 *)(*piVar1 + 0xe0) = uVar7;
      thunk_FUN_00415af0(*piVar1 + 0x20,uVar7);
      (&DAT_0055bad8)[uVar12 * 0x229] = (&DAT_0055bad8)[uVar12 * 0x229] + 1;
      cVar3 = thunk_FUN_004a4b30(acStack_c0c,0x400);
    }
    (&DAT_0055bae0)[uVar12 * 0x229] = DAT_005a95a8;
    uVar8 = thunk_FUN_0049a450(&DAT_0057fe00,DAT_005a95a8 * 0x8c,0x5c,
                               s_C__Tate_Tatuator_denis_asrc_movi_004da9c8);
    (&DAT_0055badc)[uVar12 * 0x229] = uVar8;
    puVar14 = &DAT_00635728;
    puVar15 = &DAT_0055bae4 + uVar12 * 0x229;
    for (iVar11 = 0x21; iVar11 != 0; iVar11 = iVar11 + -1) {
      *puVar15 = *puVar14;
      puVar14 = puVar14 + 1;
      puVar15 = puVar15 + 1;
    }
    puVar14 = &DAT_00635728;
    for (iVar11 = 0x21; iVar11 != 0; iVar11 = iVar11 + -1) {
      *puVar14 = 0;
      puVar14 = puVar14 + 1;
    }
    thunk_FUN_00429f00(&DAT_0055bb68 + iVar5);
    DAT_005a95a8 = 0;
    iVar5 = (&DAT_0055bb6c)[uVar12 * 0x229];
    uStack_4 = uStack_4 & 0xffffff00;
    thunk_FUN_004a4a00();
    thunk_FUN_0042ebd0(s_Info__movie___s__Cut__i_has__i_f_004da948,param_1,DAT_0055b2d0,iVar5,
                       (double)((float)(uint)(iVar13 * 8) * 0.008));
    iVar13 = iVar13 + iVar5;
    DAT_0055b2d0 = DAT_0055b2d0 + 1;
    cVar3 = thunk_FUN_004a4b30(acStack_140c,0x400);
  }
  thunk_FUN_0042ebd0(s_Info__movie___s__has__i_frames___004da910,param_1,iVar13,
                     (double)((float)(uint)(iVar13 * 8) * 0.008));
  uVar12 = DAT_0055b2d0;
  uVar9 = 0xffffffff;
  pcVar4 = s_world_textures_8BIT__004da8f4;
  do {
    pcVar16 = pcVar4;
    if (uVar9 == 0) break;
    uVar9 = uVar9 - 1;
    pcVar16 = pcVar4 + 1;
    cVar3 = *pcVar4;
    pcVar4 = pcVar16;
  } while (cVar3 != '\0');
  uVar9 = ~uVar9;
  pcVar4 = pcVar16 + -uVar9;
  pcVar16 = s_world_textures_8BIT__004d52ec;
  for (uVar10 = uVar9 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
    *(undefined4 *)pcVar16 = *(undefined4 *)pcVar4;
    pcVar4 = pcVar4 + 4;
    pcVar16 = pcVar16 + 4;
  }
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pcVar16 = *pcVar4;
    pcVar4 = pcVar4 + 1;
    pcVar16 = pcVar16 + 1;
  }
  if (uVar12 == 0) {
    thunk_FUN_0042ec60(s__s__no_cuts_in_order_file__004da8d4,auStack_80c);
  }
  DAT_00563d18 = 1;
  DAT_00563d1c = 0;
  DAT_00563d24 = 0;
  DAT_00563d20 = &DAT_0055b2d8;
  __ftol();
  uVar8 = (*DAT_005ccd64)();
  uVar8 = (*DAT_005ccd5c)(uVar8);
  uVar8 = (*DAT_005ccd58)(uVar8);
  thunk_FUN_00495230(uVar8);
  puVar14 = DAT_00563d20;
  DAT_005a95a8 = DAT_00563d20[0x202];
  puVar15 = (undefined4 *)DAT_00563d20[0x201];
  puVar17 = &DAT_0057fe00;
  for (uVar12 = (uint)(DAT_00563d20[0x202] * 0x8c) >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
    *puVar17 = *puVar15;
    puVar15 = puVar15 + 1;
    puVar17 = puVar17 + 1;
  }
  for (iVar13 = 0; iVar13 != 0; iVar13 = iVar13 + -1) {
    *(undefined1 *)puVar17 = *(undefined1 *)puVar15;
    puVar15 = (undefined4 *)((int)puVar15 + 1);
    puVar17 = (undefined4 *)((int)puVar17 + 1);
  }
  puVar15 = puVar14 + 0x203;
  puVar17 = &DAT_00635728;
  for (iVar13 = 0x21; iVar13 != 0; iVar13 = iVar13 + -1) {
    *puVar17 = *puVar15;
    puVar15 = puVar15 + 1;
    puVar17 = puVar17 + 1;
  }
  thunk_FUN_00429eb0(puVar14 + 0x224);
  uStack_4 = 0xffffffff;
  thunk_FUN_004a4a00();
  ExceptionList = pvStack_c;
  return;
}

