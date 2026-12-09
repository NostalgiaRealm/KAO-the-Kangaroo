/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004017e9 thunk_FUN_00418310
 * Signature and identifiers may be inferred. Body: 004017e9-004017ed
 * Decompiler message: 
 */

undefined4 thunk_FUN_00418310(undefined4 param_1)

{
  int iVar1;
  short *psVar2;
  undefined2 *puVar3;
  undefined2 *puVar4;
  undefined2 *puVar5;
  undefined2 *puVar6;
  char **ppcVar7;
  char **ppcVar8;
  char *apcStack_d4 [5];
  int iStack_c0;
  char *pcStack_bc;
  int iStack_b8;
  short *psStack_b4;
  char *pcStack_b0;
  char *pcStack_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  int iStack_a0;
  short *psStack_9c;
  char *apcStack_98 [7];
  undefined *puStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  char *pcStack_70;
  undefined4 uStack_6c;
  short *psStack_68;
  undefined4 uStack_64;
  char *pcStack_60;
  undefined4 uStack_5c;
  undefined4 *puStack_58;
  short *psStack_54;
  undefined4 uStack_50;
  undefined4 *puStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  
  uStack_40 = 0x41831c;
  FUN_004b2fce();
  uStack_40 = 0;
  uStack_44 = 0;
  uStack_48 = param_1;
  puStack_4c = &DAT_00522d44;
  uStack_50 = 0x41832f;
  iVar1 = FUN_004b2fc8();
  if (iVar1 != 0) {
    uStack_50 = param_1;
    psStack_54 = (short *)s_Cannot_open_avi_file__s__004ce330;
    puStack_58 = (undefined4 *)0x41833e;
    thunk_FUN_0042ec60();
  }
  uStack_50 = 0;
  psStack_54 = (short *)0x73646976;
  puStack_58 = &DAT_00522d30;
  uStack_5c = DAT_00522d44;
  pcStack_60 = (char *)0x418358;
  iVar1 = FUN_004b2fc2();
  if (iVar1 != 0) {
    pcStack_60 = s_Cant_get_video_stream_004ce314;
    uStack_64 = 0x418366;
    thunk_FUN_0042ec60();
  }
  pcStack_60 = (char *)0x0;
  uStack_64 = 0x73647561;
  psStack_68 = (short *)&DAT_00522c98;
  uStack_6c = DAT_00522d44;
  pcStack_70 = (char *)0x418381;
  iVar1 = FUN_004b2fc2();
  if (iVar1 != 0) {
    pcStack_70 = s_Cant_get_sound_stream_004ce2f8;
    uStack_74 = 0x41838f;
    thunk_FUN_0042ec60();
  }
  pcStack_70 = (char *)0x418398;
  iVar1 = (*DAT_005ccd64)();
  pcStack_70 = (char *)(uint)(iVar1 == 0x20);
  uStack_74 = DAT_00522d30;
  uStack_78 = 0x4183b5;
  DAT_00522d34 = FUN_004b2fbc();
  if (DAT_00522d34 == 0) {
    uStack_78 = 0x4183c3;
    FUN_004b2fb6();
    return 0;
  }
  uStack_78 = 0x8c;
  puStack_7c = &DAT_00522ca0;
  apcStack_98[6] = (char *)DAT_00522d30;
  apcStack_98[5] = (char *)0x4183e3;
  iVar1 = FUN_004b2fb0();
  if (iVar1 != 0) {
    apcStack_98[5] = (char *)param_1;
    apcStack_98[4] = s_Cannot_get_info_of_avi_file__s___004ce2d0;
    apcStack_98[3] = (char *)0x4183f2;
    thunk_FUN_0042ec60();
  }
  apcStack_98[5] = (char *)&DAT_00522c9c;
  apcStack_98[4] = (char *)0x0;
  apcStack_98[3] = (char *)DAT_00522c98;
  apcStack_98[2] = (char *)0x418408;
  apcStack_98[2] = (char *)FUN_004b2faa();
  apcStack_98[1] = (char *)DAT_00522c98;
  apcStack_98[0] = (char *)0x418414;
  iVar1 = FUN_004b2fa4();
  if (iVar1 != 0) {
    apcStack_98[0] = s_p_AVIStreamReadFormat_failed_004ce2ac;
    psStack_9c = (short *)0x418422;
    thunk_FUN_0042ec60();
  }
  apcStack_98[0] = s_c__tate_tatuator_denis_ainc_safe_004cd338;
  psStack_9c = (short *)0x62;
  iStack_a0 = DAT_00522c9c;
  uStack_a4 = 0x418437;
  psVar2 = (short *)thunk_FUN_0049a380();
  apcStack_98[0] = (char *)&DAT_00522c9c;
  iStack_a0 = DAT_00522c98;
  uStack_a4 = 0x418452;
  psStack_9c = psVar2;
  psStack_54 = psVar2;
  uStack_a4 = FUN_004b2faa();
  uStack_a8 = DAT_00522c98;
  pcStack_ac = (char *)0x41845f;
  iVar1 = FUN_004b2fa4();
  if (iVar1 != 0) {
    pcStack_ac = s_Error___AVIStreamReadFormat_004ce288;
    pcStack_b0 = (char *)0x41846d;
    thunk_FUN_0042ec60();
  }
  if (*psVar2 != 1) {
    pcStack_ac = s_Not_supported_audio_compresion_f_004ce248;
    pcStack_b0 = (char *)0x418480;
    thunk_FUN_0042ec60();
  }
  psStack_b4 = psVar2;
  if (DAT_005edfac == 0) {
    pcStack_ac = (char *)DAT_00522c98;
    pcStack_b0 = (char *)0x41849b;
    DAT_00522c9c = FUN_004b2f9e();
    pcStack_b0 = s_c__tate_tatuator_denis_ainc_safe_004cd338;
    iStack_b8 = DAT_00522c9c << 2;
    psStack_b4 = (short *)0x62;
    pcStack_bc = (char *)0x4184b0;
    puVar3 = (undefined2 *)thunk_FUN_0049a380();
    iStack_b8 = DAT_00522c9c * 4;
    pcStack_b0 = (char *)0x0;
    psStack_b4 = (short *)0x0;
    iStack_c0 = DAT_00522c9c;
    apcStack_d4[4] = (char *)0x0;
    apcStack_d4[3] = (char *)DAT_00522c98;
    apcStack_d4[2] = (char *)0x4184d6;
    pcStack_bc = (char *)puVar3;
    iVar1 = FUN_004b2f98();
    if (iVar1 != 0) {
      pcStack_ac = s_Avi_stream_read2_failed_004ce22c;
      pcStack_b0 = (char *)0x4184e4;
      thunk_FUN_0042ec60();
    }
    pcStack_ac = s_c__tate_tatuator_denis_ainc_safe_004cd338;
    psStack_b4 = (short *)(DAT_00522c9c << 2);
    pcStack_b0 = (char *)0x62;
    iStack_b8 = 0x4184fc;
    puVar4 = (undefined2 *)thunk_FUN_0049a380();
    apcStack_98[6] = (char *)*(undefined4 *)(psVar2 + 2);
    iVar1 = 0;
    uStack_78 = CONCAT22(0x10,(undefined2)uStack_78);
    pcStack_70 = (char *)(DAT_00522c9c * 2);
    puVar5 = puVar3;
    puVar6 = puVar4;
    if (0 < DAT_00522c9c) {
      do {
        iVar1 = iVar1 + 1;
        *puVar6 = *puVar5;
        puVar5 = puVar5 + 2;
        puVar6 = puVar6 + 1;
      } while (iVar1 < DAT_00522c9c);
    }
    ppcVar7 = apcStack_98;
    ppcVar8 = apcStack_d4;
    for (iVar1 = 0xb; iVar1 != 0; iVar1 = iVar1 + -1) {
      *ppcVar8 = *ppcVar7;
      ppcVar7 = ppcVar7 + 1;
      ppcVar8 = ppcVar8 + 1;
    }
    thunk_FUN_0049c940(&DAT_00522d3c);
    thunk_FUN_0049cb60(DAT_00522d3c,0,puVar4,DAT_00522c9c * 2);
    pcStack_ac = (char *)0x0;
    pcStack_b0 = (char *)DAT_00522d3c;
    psStack_b4 = (short *)0x41857f;
    thunk_FUN_0049cd10();
    psStack_b4 = (short *)0x2710;
    iStack_b8 = DAT_00522d3c;
    pcStack_bc = (char *)0x418590;
    thunk_FUN_0049cd50();
    iVar1 = 0;
    if (0 < DAT_00522c9c) {
      puVar5 = puVar3 + 1;
      puVar6 = puVar4;
      do {
        iVar1 = iVar1 + 1;
        *puVar6 = *puVar5;
        puVar5 = puVar5 + 2;
        puVar6 = puVar6 + 1;
      } while (iVar1 < DAT_00522c9c);
    }
    ppcVar7 = apcStack_98;
    ppcVar8 = apcStack_d4;
    for (iVar1 = 0xb; iVar1 != 0; iVar1 = iVar1 + -1) {
      *ppcVar8 = *ppcVar7;
      ppcVar7 = ppcVar7 + 1;
      ppcVar8 = ppcVar8 + 1;
    }
    thunk_FUN_0049c940(&DAT_00522d38);
    thunk_FUN_0049cb60(DAT_00522d38,0,puVar4,DAT_00522c9c * 2);
    pcStack_ac = (char *)0x0;
    pcStack_b0 = (char *)DAT_00522d38;
    psStack_b4 = (short *)0x4185fe;
    thunk_FUN_0049cd10();
    psStack_b4 = (short *)0xffffd8f0;
    iStack_b8 = DAT_00522d38;
    pcStack_bc = (char *)0x41860e;
    thunk_FUN_0049cd50();
    pcStack_bc = s_c__tate_tatuator_denis_ainc_safe_004cd338;
    iStack_c0 = 0x5e;
    apcStack_d4[3] = (char *)0x41861b;
    apcStack_d4[4] = (char *)puVar4;
    thunk_FUN_0049a740();
    apcStack_d4[3] = s_c__tate_tatuator_denis_ainc_safe_004cd338;
    apcStack_d4[2] = (char *)0x5e;
    apcStack_d4[0] = (char *)0x418628;
    apcStack_d4[1] = (char *)puVar3;
    thunk_FUN_0049a740();
    psStack_b4 = psStack_68;
  }
  pcStack_ac = s_c__tate_tatuator_denis_ainc_safe_004cd338;
  pcStack_b0 = (char *)0x5e;
  iStack_b8 = 0x41863c;
  thunk_FUN_0049a740();
  DAT_004ce228 = 1;
  return 1;
}

