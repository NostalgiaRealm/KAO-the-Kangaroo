/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0045b770 FUN_0045b770
 * Signature and identifiers may be inferred. Body: 0045b770-0045c0ba
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0045b770(void)

{
  char cVar1;
  float fVar2;
  float fVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  char *pcVar8;
  char *pcVar9;
  undefined1 local_228 [4];
  undefined4 *local_224;
  undefined4 *local_220;
  undefined4 *local_21c;
  undefined4 *local_218;
  undefined4 *local_214;
  undefined4 *local_210;
  undefined4 *local_20c;
  undefined4 *local_208;
  char *local_204;
  undefined1 local_200 [256];
  char local_100 [256];
  
  uVar5 = 0xffffffff;
  pcVar8 = &DAT_00522c90;
  do {
    pcVar9 = pcVar8;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar9 = pcVar8 + 1;
    cVar1 = *pcVar8;
    pcVar8 = pcVar9;
  } while (cVar1 != '\0');
  uVar5 = ~uVar5;
  pcVar8 = pcVar9 + -uVar5;
  pcVar9 = (char *)&DAT_0055ad38;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar9 = *(undefined4 *)pcVar8;
    pcVar8 = pcVar8 + 4;
    pcVar9 = pcVar9 + 4;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar9 = *pcVar8;
    pcVar8 = pcVar8 + 1;
    pcVar9 = pcVar9 + 1;
  }
  thunk_FUN_00473140(s_dsp_effect_004da8c4,&DAT_0055ad38);
  uVar5 = 0xffffffff;
  iVar7 = 0;
  pcVar8 = (char *)&DAT_004cd6e0;
  do {
    pcVar9 = pcVar8;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar9 = pcVar8 + 1;
    cVar1 = *pcVar8;
    pcVar8 = pcVar9;
  } while (cVar1 != '\0');
  uVar5 = ~uVar5;
  pcVar8 = pcVar9 + -uVar5;
  pcVar9 = (char *)&DAT_0055ad4c;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar9 = *(undefined4 *)pcVar8;
    pcVar8 = pcVar8 + 4;
    pcVar9 = pcVar9 + 4;
  }
  DAT_0055b1c4 = 0;
  DAT_0055ad2c = 0;
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar9 = *pcVar8;
    pcVar8 = pcVar8 + 1;
    pcVar9 = pcVar9 + 1;
  }
  uVar5 = 0xffffffff;
  pcVar8 = (char *)&DAT_004cd6e0;
  do {
    pcVar9 = pcVar8;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar9 = pcVar8 + 1;
    cVar1 = *pcVar8;
    pcVar8 = pcVar9;
  } while (cVar1 != '\0');
  uVar5 = ~uVar5;
  DAT_0055acec = 0;
  _DAT_0055ad20 = 1;
  pcVar8 = pcVar9 + -uVar5;
  pcVar9 = (char *)&DAT_0055b08c;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar9 = *(undefined4 *)pcVar8;
    pcVar8 = pcVar8 + 4;
    pcVar9 = pcVar9 + 4;
  }
  _DAT_0055ad14 = 0x3f800000;
  DAT_0055ad28 = 0xffffffff;
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar9 = *pcVar8;
    pcVar8 = pcVar8 + 1;
    pcVar9 = pcVar9 + 1;
  }
  _DAT_0055acf0 = 0x3f800000;
  _DAT_0055ad24 = 0x44000000;
  thunk_FUN_00472670(s_sky_type_004da8b8,&DAT_0055b1c4);
  thunk_FUN_00473140(s_sky_tex1name_004da8a8,&DAT_0055ad4c);
  thunk_FUN_00472da0(s_sky_tex1alpha_004da898,&DAT_0055ad2c);
  thunk_FUN_00472670(s_sky_type_004da8b8,&DAT_0055b1c4);
  thunk_FUN_00473140(s_sky_tex2name_004da888,&DAT_0055b08c);
  thunk_FUN_00472da0(s_sky_tex2alpha_004da878,&DAT_0055acec);
  thunk_FUN_00472670(s_sky_urepeat_004da868,&DAT_0055ad20);
  thunk_FUN_00472c30(s_sky_movedelta_004da858,&DAT_0055ad14);
  thunk_FUN_00472440(s_sky_color_004da84c,&DAT_0055ad28);
  thunk_FUN_00472c30(s_sky_fogcoef_004da83c,&DAT_0055acf0);
  thunk_FUN_00472c30(s_sky_height_004da82c,&DAT_0055ad24);
  uVar5 = 0xffffffff;
  pcVar8 = s_heart_004da824;
  do {
    pcVar9 = pcVar8;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar9 = pcVar8 + 1;
    cVar1 = *pcVar8;
    pcVar8 = pcVar9;
  } while (cVar1 != '\0');
  uVar5 = ~uVar5;
  pcVar8 = pcVar9 + -uVar5;
  pcVar9 = (char *)&DAT_0055ae68;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar9 = *(undefined4 *)pcVar8;
    pcVar8 = pcVar8 + 4;
    pcVar9 = pcVar9 + 4;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar9 = *pcVar8;
    pcVar8 = pcVar8 + 1;
    pcVar9 = pcVar9 + 1;
  }
  DAT_0055ad10 = 1;
  thunk_FUN_00473140(s_heart_texname_004da814,&DAT_0055ae68);
  thunk_FUN_00472da0(s_heart_texalpha_004da800,&DAT_0055ad10);
  DAT_0055b06c = 0xff000000;
  DAT_0055b070 = 0xff000000;
  thunk_FUN_00472440(s_background_color1_004da7e8,&DAT_0055b06c);
  thunk_FUN_00472440(s_background_color2_004da7d0,&DAT_0055b070);
  DAT_0055ad1c = DAT_0055b070;
  DAT_0055ad18 = DAT_0055b06c;
  DAT_0055ad08 = 0;
  DAT_0055ae60 = 0xffbebebe;
  DAT_0055ad30 = 0x400;
  DAT_0055ad48 = 0x800;
  DAT_0055ae50 = 1;
  thunk_FUN_00472da0(s_fog_enable_004da7c0,&DAT_0055ad08);
  thunk_FUN_00472440(s_fog_color_004da7b4,&DAT_0055ae60);
  thunk_FUN_00472670(s_fog_min_004da7a8,&DAT_0055ad30);
  thunk_FUN_00472670(s_fog_max_004da79c,&DAT_0055ad48);
  thunk_FUN_00472da0(s_fog_farclip_004da78c,&DAT_0055ae50);
  DAT_0055b1c8 = DAT_0055ad48;
  DAT_0055ace4 = DAT_0055ae60;
  _DAT_0055b1cc = DAT_0055ad30;
  uVar5 = 0xffffffff;
  pcVar8 = (char *)&DAT_004da788;
  do {
    pcVar9 = pcVar8;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar9 = pcVar8 + 1;
    cVar1 = *pcVar8;
    pcVar8 = pcVar9;
  } while (cVar1 != '\0');
  uVar5 = ~uVar5;
  DAT_0055acf8 = DAT_0055ad08;
  pcVar8 = pcVar9 + -uVar5;
  pcVar9 = (char *)&DAT_0055af68;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar9 = *(undefined4 *)pcVar8;
    pcVar8 = pcVar8 + 4;
    pcVar9 = pcVar9 + 4;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar9 = *pcVar8;
    pcVar8 = pcVar8 + 1;
    pcVar9 = pcVar9 + 1;
  }
  DAT_0055ad34 = 0;
  _DAT_0055b194 = 200;
  DAT_0055b088 = 0xff3587f4;
  _DAT_0055ae5c = 0x3f000000;
  _DAT_0055b1b8 = 0x3e99999a;
  _DAT_0055b19c = 0;
  _DAT_0055b1a0 = 0;
  _DAT_0055b1a4 = 0;
  _DAT_0055b1a8 = 0;
  _DAT_0055b1ac = 0;
  _DAT_0055b1b0 = 0;
  thunk_FUN_00472da0(s_sea_enable_004da778,&DAT_0055ad34);
  thunk_FUN_00473140(s_sea_texname_004da768,&DAT_0055af68);
  thunk_FUN_00472670(s_sea_alpha_004da75c,&DAT_0055b194);
  thunk_FUN_00472440(s_sea_color_004da750,&DAT_0055b088);
  thunk_FUN_00472c30(s_sea_utile_004da744,&DAT_0055ae5c);
  thunk_FUN_00472c30(s_sea_vtile_004da738,&DAT_0055b1b8);
  thunk_FUN_00472fd0(s_sea_point1_004da728,&DAT_0055b19c);
  thunk_FUN_00472fd0(s_sea_point2_004da718,&DAT_0055b1a8);
  DAT_0055b18c = 0x43480000;
  DAT_0055ad00 = 1;
  DAT_0055ad0c = 0x42700000;
  DAT_0055b1c0 = 0x43480000;
  _DAT_0055b078 = 0;
  DAT_0055b1b4 = 0;
  _DAT_0055acf4 = 0x42a00000;
  DAT_0055b068 = 0;
  _DAT_0055ae64 = 0.0;
  thunk_FUN_00472da0(s_cma_follow_004da708,&DAT_0055ad00);
  thunk_FUN_00472c30(s_cma_dist_004da6fc,&DAT_0055b18c);
  thunk_FUN_00472c30(s_cma_target_004da6ec,&DAT_0055ad0c);
  thunk_FUN_00472c30(s_cma_origin_004da6dc,&DAT_0055b1c0);
  thunk_FUN_00472c30(s_cma_angle_004da6d0,&DAT_0055b078);
  thunk_FUN_00472da0(s_cma_file_004da6c4,&DAT_0055b1b4);
  thunk_FUN_00472c30(s_cma_look_origin_004da6b0,&DAT_0055acf4);
  thunk_FUN_00472da0(s_cma_look_disable_004da69c,&DAT_0055b068);
  thunk_FUN_00472c30(s_cma_fov_004da690,&DAT_0055ae64);
  if (_DAT_0055ae64 != 0.0) {
    if (10.0 <= _DAT_0055ae64) {
      if (170.0 < _DAT_0055ae64) {
        _DAT_0055ae64 = 170.0;
      }
    }
    else {
      _DAT_0055ae64 = 10.0;
    }
  }
  _DAT_0055b190 = 1024.0;
  DAT_0055b198 = 2048.0;
  _DAT_0055b074 = 1024.0;
  DAT_0055ae58 = 2048.0;
  thunk_FUN_00472c30(s_enemies_shdw_blend_min_004da674,&DAT_0055b074);
  thunk_FUN_00472c30(s_enemies_shdw_blend_max_004da658,&DAT_0055ae58);
  thunk_FUN_00472c30(s_enemies_mesh_blend_min_004da63c,&DAT_0055b190);
  thunk_FUN_00472c30(s_enemies_mesh_blend_max_004da620,&DAT_0055b198);
  DAT_0055ace8 = 0;
  thunk_FUN_00472da0(s_menu_enable_004da610,&DAT_0055ace8);
  DAT_0055b07c = 1;
  DAT_0055acfc = 0;
  thunk_FUN_00472da0(s_denis_enable_004da600,&DAT_0055b07c);
  thunk_FUN_00472da0(s_denis_cosmos_004da5f0,&DAT_0055acfc);
  DAT_004da468 = 0xffffffff;
  thunk_FUN_00472670(s_sound_track_004da5e0,&DAT_004da468);
  fVar3 = DAT_0055b198;
  fVar2 = DAT_0055ae58;
  if (DAT_0055b198 < _DAT_0055b190) {
    DAT_0055b198 = _DAT_0055b190;
    _DAT_0055b190 = fVar3;
  }
  if (DAT_0055ae58 < _DAT_0055b074) {
    DAT_0055ae58 = _DAT_0055b074;
    _DAT_0055b074 = fVar2;
  }
  do {
    local_210 = &DAT_005f1fe8 + iVar7 * 0x75;
    local_204 = (char *)(&DAT_005f200c + iVar7 * 0x75);
    *local_210 = 0;
    local_218 = &DAT_005f1fec + iVar7 * 0x75;
    *local_218 = 0;
    local_208 = &DAT_005f1ff0 + iVar7 * 0x75;
    *local_208 = 0x43000000;
    local_224 = &DAT_005f1ff8 + iVar7 * 0x75;
    *local_224 = 0x3f800000;
    local_214 = &DAT_005f1ff4 + iVar7 * 0x75;
    *local_214 = 0x80;
    local_220 = &DAT_005f1ffc + iVar7 * 0x75;
    *local_220 = 0x3f800000;
    local_21c = &DAT_005f2000 + iVar7 * 0x75;
    *local_21c = 0x3f800000;
    local_20c = &DAT_005f2004 + iVar7 * 0x75;
    *local_20c = 0;
    uVar5 = 0xffffffff;
    pcVar8 = (char *)&DAT_004cd6e0;
    do {
      pcVar9 = pcVar8;
      if (uVar5 == 0) break;
      uVar5 = uVar5 - 1;
      pcVar9 = pcVar8 + 1;
      cVar1 = *pcVar8;
      pcVar8 = pcVar9;
    } while (cVar1 != '\0');
    uVar5 = ~uVar5;
    pcVar8 = pcVar9 + -uVar5;
    pcVar9 = local_204;
    for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
      *(undefined4 *)pcVar9 = *(undefined4 *)pcVar8;
      pcVar8 = pcVar8 + 4;
      pcVar9 = pcVar9 + 4;
    }
    for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
      *pcVar9 = *pcVar8;
      pcVar8 = pcVar8 + 1;
      pcVar9 = pcVar9 + 1;
    }
    if (iVar7 == 0) {
      uVar5 = 0xffffffff;
      pcVar8 = s_moon__004da5d8;
      do {
        pcVar9 = pcVar8;
        if (uVar5 == 0) break;
        uVar5 = uVar5 - 1;
        pcVar9 = pcVar8 + 1;
        cVar1 = *pcVar8;
        pcVar8 = pcVar9;
      } while (cVar1 != '\0');
      uVar5 = ~uVar5;
      pcVar8 = pcVar9 + -uVar5;
      pcVar9 = local_100;
      for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        *(undefined4 *)pcVar9 = *(undefined4 *)pcVar8;
        pcVar8 = pcVar8 + 4;
        pcVar9 = pcVar9 + 4;
      }
      for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
        *pcVar9 = *pcVar8;
        pcVar8 = pcVar8 + 1;
        pcVar9 = pcVar9 + 1;
      }
    }
    else {
      FUN_004b364e(local_100,s_moon_d__004da5cc,iVar7);
    }
    FUN_004b364e(local_200,s__senable_004da5c0,local_100);
    thunk_FUN_00472da0(local_200,local_210);
    FUN_004b364e(local_200,s__stexture_004da5b4,local_100);
    thunk_FUN_00473140(local_200,local_204);
    FUN_004b364e(local_200,s__sangle_004da5a8,local_100);
    thunk_FUN_00472c30(local_200,local_218);
    FUN_004b364e(local_200,s__sheight_004da59c,local_100);
    thunk_FUN_00472c30(local_200,local_208);
    FUN_004b364e(local_200,s__sscale_004da590,local_100);
    thunk_FUN_00472c30(local_200,local_224);
    FUN_004b364e(local_200,s__sscalex_004da584,local_100);
    thunk_FUN_00472c30(local_200,local_220);
    FUN_004b364e(local_200,s__sscaley_004da578,local_100);
    thunk_FUN_00472c30(local_200,local_21c);
    FUN_004b364e(local_200,s__salpha_004da56c,local_100);
    thunk_FUN_00472670(local_200,local_214);
    FUN_004b364e(local_200,s__shorizontal_004da55c,local_100);
    thunk_FUN_00472670(local_200,local_20c);
    iVar7 = iVar7 + 1;
    if (7 < iVar7) {
      DAT_0055ae4c = 0;
      thunk_FUN_00472670(s_smoke_type_004da54c,&DAT_0055ae4c);
      thunk_FUN_00472da0(s_bonus_easy_004da53c,local_228);
      thunk_FUN_00472da0(s_bonus_normal_004da52c,local_228);
      thunk_FUN_00472da0(s_bonus_hard_004da51c,local_228);
      thunk_FUN_00473c50();
      uVar4 = __ftol();
      uVar4 = (*DAT_005ccd64)(uVar4);
      uVar4 = (*DAT_005ccd5c)(uVar4);
      uVar4 = (*DAT_005ccd58)(uVar4);
      thunk_FUN_00495230(uVar4);
      return;
    }
  } while( true );
}

