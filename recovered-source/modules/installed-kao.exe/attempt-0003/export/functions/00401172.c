/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401172 thunk_FUN_0044c1e0
 * Signature and identifiers may be inferred. Body: 00401172-00401176
 * Decompiler message: 
 */

void thunk_FUN_0044c1e0(undefined1 *param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  uint uVar6;
  uint uVar7;
  char *pcVar8;
  float10 fVar9;
  undefined1 *puVar10;
  char *pcVar11;
  undefined1 *puVar12;
  undefined4 uVar13;
  uint uStack_618;
  int iStack_614;
  undefined1 auStack_610 [4];
  undefined1 auStack_60c [4];
  undefined1 auStack_608 [4];
  undefined1 auStack_604 [4];
  undefined4 auStack_600 [128];
  undefined1 auStack_400 [1024];
  
  uVar2 = (*DAT_005ccd64)(0);
  uVar2 = (*DAT_005ccd5c)(uVar2);
  uVar2 = (*DAT_005ccd58)(uVar2);
  thunk_FUN_00495230(uVar2);
  thunk_FUN_00439440(DAT_004d3468);
  thunk_FUN_00447f50();
  thunk_FUN_00418fa0();
  thunk_FUN_00448350(&DAT_00557c90,&DAT_005581bc,0x10,s_demos_win_demos_def_004d31cc);
  thunk_FUN_00448350(&DAT_00557760,&DAT_005581c0,0x40,s_world_levels_def_004d31b8);
  if (DAT_005581bc == 0) {
    thunk_FUN_0042ec60(s_no_demos_in_list__004d31a0);
  }
  if (DAT_005581c0 == 0) {
    thunk_FUN_0042ec60(s_no_levels_in_list__004d3188);
  }
  thunk_FUN_004a5480();
  (*DAT_005ccd80)(DAT_004d2d4c);
  fVar9 = (float10)thunk_FUN_0045a3c0(DAT_004d2d4c);
  DAT_004d5da8 = (float)fVar9;
  thunk_FUN_004070e0(DAT_004d5da4);
  thunk_FUN_004b0500();
  thunk_FUN_00458740();
  DAT_005581b4 = 1;
  DAT_004d2d64 = thunk_FUN_0049e5c0(s_engine_sfx_test_004d3288,0);
  if (DAT_00557d90 != 0) {
    uVar6 = 0;
    if (DAT_005581bc != 0) {
      puVar5 = &DAT_00557c90;
      do {
        if (DAT_00559c9c == 0) {
          uVar2 = *puVar5;
          pcVar11 = s_demos_win__s_004d3268;
        }
        else {
          uVar2 = *puVar5;
          pcVar11 = s_demos_dc__s_004d3278;
        }
        FUN_004b364e(auStack_400,pcVar11,uVar2);
        thunk_FUN_0044a7f0(0,auStack_400,0);
        thunk_FUN_0049a660(s_Memory_Statistics__004d324c,0);
        uVar6 = uVar6 + 1;
        puVar5 = puVar5 + 1;
      } while (uVar6 < DAT_005581bc);
    }
    thunk_FUN_00448350(auStack_600,&uStack_618,0x80,s_world_loadtest_def_004d3234);
    iStack_614 = 0;
    uVar6 = uStack_618;
    do {
      uVar7 = 0;
      DAT_004d2d48 = 1 << ((byte)iStack_614 & 0x1f);
      if (uVar6 != 0) {
        puVar5 = auStack_600;
        do {
          uVar2 = *puVar5;
          iVar3 = FUN_004c0fb0(uVar2,s_movie_004d3144,5);
          uVar13 = uVar2;
          if (iVar3 == 0) {
            uVar13 = 0;
          }
          thunk_FUN_0044a7f0(uVar2,0,uVar13);
          thunk_FUN_0049a660(s_Memory_Statistics__004d324c,0);
          uVar7 = uVar7 + 1;
          puVar5 = puVar5 + 1;
          uVar6 = uStack_618;
        } while (uVar7 < uStack_618);
      }
      iStack_614 = iStack_614 + 1;
    } while (iStack_614 < 3);
    uVar7 = 0;
    if (uVar6 != 0) {
      puVar5 = auStack_600;
      do {
        thunk_FUN_0049a740(*puVar5,0x86,s_C__Tate_Tatuator_denis_asrc_game_004d2d74);
        *puVar5 = 0;
        uVar7 = uVar7 + 1;
        puVar5 = puVar5 + 1;
      } while (uVar7 < uStack_618);
    }
    uStack_618 = 0;
    thunk_FUN_0042ec60(s_LoadTest__OK__004d3224);
  }
  if (DAT_00557d44 == 0) {
    if (param_1 == (undefined1 *)0x0) {
      param_1 = &DAT_004d3164;
    }
    pcVar11 = (char *)thunk_FUN_0042f010(param_1);
    if ((pcVar11 == (char *)0x0) || (iVar3 = __strcmpi(pcVar11,&DAT_004d3220), iVar3 != 0)) {
      DAT_0056600c = 3;
      iVar3 = FUN_004c0fb0(param_1,s_movie_004d3144,5);
      if (iVar3 != 0) {
        thunk_FUN_004a4310(param_1);
      }
      puVar12 = (undefined1 *)0x0;
      puVar10 = param_1;
    }
    else {
      puVar10 = (undefined1 *)0x0;
      puVar12 = param_1;
    }
    thunk_FUN_0044a7f0(puVar10,puVar12,0);
  }
  (*DAT_005ccd6c)(auStack_60c,auStack_604,auStack_610,auStack_608,&uStack_618,&iStack_614);
  DAT_004dfb5c = 0;
  thunk_FUN_00453ff0();
  if (DAT_0055a0d0 == 0) {
LAB_0044c63b:
    if (DAT_00557d44 != 0) {
      thunk_FUN_0044a450();
      thunk_FUN_00453f40(0);
      thunk_FUN_004a4e00();
      uVar6 = 0xffffffff;
      DAT_00557d3c = 0;
      pcVar11 = &DAT_004d3164;
      do {
        pcVar8 = pcVar11;
        if (uVar6 == 0) break;
        uVar6 = uVar6 - 1;
        pcVar8 = pcVar11 + 1;
        cVar1 = *pcVar11;
        pcVar11 = pcVar8;
      } while (cVar1 != '\0');
      uVar6 = ~uVar6;
      DAT_00557d38 = 6;
      pcVar11 = pcVar8 + -uVar6;
      pcVar8 = &DAT_0055a888;
      for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
        *(undefined4 *)pcVar8 = *(undefined4 *)pcVar11;
        pcVar11 = pcVar11 + 4;
        pcVar8 = pcVar8 + 4;
      }
      for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *pcVar8 = *pcVar11;
        pcVar11 = pcVar11 + 1;
        pcVar8 = pcVar8 + 1;
      }
      uVar6 = 0xffffffff;
      pcVar11 = &DAT_004d3164;
      do {
        pcVar8 = pcVar11;
        if (uVar6 == 0) break;
        uVar6 = uVar6 - 1;
        pcVar8 = pcVar11 + 1;
        cVar1 = *pcVar11;
        pcVar11 = pcVar8;
      } while (cVar1 != '\0');
      uVar6 = ~uVar6;
      pcVar11 = pcVar8 + -uVar6;
      pcVar8 = (char *)&DAT_00557cd4;
      for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
        *(undefined4 *)pcVar8 = *(undefined4 *)pcVar11;
        pcVar11 = pcVar11 + 4;
        pcVar8 = pcVar8 + 4;
      }
      for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        *pcVar8 = *pcVar11;
        pcVar11 = pcVar11 + 1;
        pcVar8 = pcVar8 + 1;
      }
      goto LAB_0044c6c2;
    }
  }
  else if (DAT_00557d44 != 0) {
    thunk_FUN_00453b60(1);
    thunk_FUN_0044a450();
    thunk_FUN_00453db0(0xff000000);
    thunk_FUN_004538e0(1);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_00453f70(0xf0);
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,1);
    thunk_FUN_004a4e00();
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bc40,0x78);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_00453fb0(0xf0);
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,1);
    thunk_FUN_0044a450();
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    iVar3 = thunk_FUN_00418310(s_x_ray_avi_004d3214);
    if (iVar3 != 0) {
      thunk_FUN_0044a450();
      thunk_FUN_004a78f0(reviewed_ilt_target_0044c120,0);
    }
    thunk_FUN_0044a450();
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    iVar4 = thunk_FUN_00418310(s_tate_avi_004d3208);
    if (iVar4 != 0) {
      thunk_FUN_0044a450();
      thunk_FUN_004a78f0(reviewed_ilt_target_0044c120,0);
    }
    if (iVar4 == 0 || iVar3 == 0) {
      thunk_FUN_00453db0(0xff000000);
      thunk_FUN_004538e0(2);
      thunk_FUN_004a4e00();
      DAT_00557d3c = 0;
      thunk_FUN_00453f70(0xf0);
      thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,2);
      thunk_FUN_004a4e00();
      thunk_FUN_004a78f0(reviewed_ilt_target_0044bc40,0x78);
      thunk_FUN_004a4e00();
      DAT_00557d3c = 0;
      thunk_FUN_00453fb0(0xf0);
      thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,2);
    }
    thunk_FUN_00453c70(1);
    goto LAB_0044c63b;
  }
  thunk_FUN_00453f40(0);
  thunk_FUN_004a4e00();
  DAT_00557d3c = 0;
LAB_0044c6c2:
  if ((DAT_00557d44 != 0) && (DAT_0055a0c4 != 0)) {
    thunk_FUN_0044eef0();
    DAT_00557d38 = 0;
    thunk_FUN_0049a660(s_memory_report__004d31f4,0);
    thunk_FUN_0044a7f0(s_movies_intro_004d31e4,0,0);
    thunk_FUN_00453f40(0);
    thunk_FUN_00453f70(0x7d);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_0044e140();
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bdd0,1);
    DAT_004d2d54 = 1;
    thunk_FUN_00406fb0();
    thunk_FUN_00451940();
    thunk_FUN_0045a1c0(0,0,1,0xffffffff,0);
    DAT_00557d40 = 0;
    DAT_00557d38 = 6;
  }
  if ((DAT_00632cb4 != 0) && (DAT_00632cb4 != 0)) {
    DAT_00632cb4 = 0;
    thunk_FUN_004a4dc0();
    thunk_FUN_0049fe00();
  }
  DAT_005581e0 = 0;
  DAT_005581dc = 0;
  thunk_FUN_0049a660(s_memory_report__004d31f4,0);
  thunk_FUN_004a78f0(reviewed_ilt_target_0044bdd0,0);
  thunk_FUN_0049a660(s_memory_report__004d31f4,0);
  DAT_004d2d54 = 1;
  thunk_FUN_00406fb0();
  thunk_FUN_00451940();
  thunk_FUN_0045a1c0(0,0,1,0xffffffff,0);
  DAT_00557d40 = 0;
  if ((DAT_0055a0cc != 0) && (DAT_00557d44 != 0)) {
    thunk_FUN_00453b60(0);
    thunk_FUN_0044a450();
    thunk_FUN_00453db0(0xff000000);
    thunk_FUN_004538e0(1);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_00453f70(0xf0);
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,1);
    thunk_FUN_004a4e00();
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bc40,0x78);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_00453fb0(0xf0);
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,1);
    thunk_FUN_00453db0(0xff000000);
    thunk_FUN_004538e0(2);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_00453f70(0xf0);
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,2);
    thunk_FUN_004a4e00();
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bc40,0x78);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_00453fb0(0xf0);
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,2);
    thunk_FUN_00453db0(0xff000000);
    thunk_FUN_004538e0(3);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_00453f70(0xf0);
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,3);
    thunk_FUN_004a4e00();
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bc40,0x78);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_00453fb0(0xf0);
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,3);
    thunk_FUN_00453db0(0xff000000);
    thunk_FUN_004538e0(4);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_00453f70(0xf0);
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,4);
    thunk_FUN_004a4e00();
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bc40,0x78);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_00453fb0(0xf0);
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,4);
    thunk_FUN_00453db0(0xff000000);
    thunk_FUN_004538e0(5);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_00453f70(0xf0);
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,5);
    thunk_FUN_004a4e00();
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bc40,0x78);
    thunk_FUN_004a4e00();
    DAT_00557d3c = 0;
    thunk_FUN_00453fb0(0xf0);
    thunk_FUN_004a78f0(reviewed_ilt_target_0044bbb0,5);
    thunk_FUN_00453c70(0);
  }
  if (DAT_005581b4 != 0) {
    thunk_FUN_0045d300();
    thunk_FUN_0045a360();
    thunk_FUN_004ae670();
    thunk_FUN_004a5590();
    uVar6 = 0;
    if (DAT_005581bc != 0) {
      puVar5 = &DAT_00557c90;
      do {
        thunk_FUN_0049a740(*puVar5,0x86,s_C__Tate_Tatuator_denis_asrc_game_004d2d74);
        uVar7 = DAT_005581bc;
        *puVar5 = 0;
        uVar6 = uVar6 + 1;
        puVar5 = puVar5 + 1;
      } while (uVar6 < uVar7);
    }
    uVar6 = 0;
    DAT_005581bc = 0;
    if (DAT_005581c0 != 0) {
      puVar5 = &DAT_00557760;
      do {
        thunk_FUN_0049a740(*puVar5,0x86,s_C__Tate_Tatuator_denis_asrc_game_004d2d74);
        uVar7 = DAT_005581c0;
        *puVar5 = 0;
        uVar6 = uVar6 + 1;
        puVar5 = puVar5 + 1;
      } while (uVar6 < uVar7);
    }
    DAT_005581c0 = 0;
    thunk_FUN_00451940();
    thunk_FUN_004517c0();
    thunk_FUN_00418fe0();
    thunk_FUN_0041be30();
    thunk_FUN_0049ba70();
    thunk_FUN_0049a6b0(1);
    thunk_FUN_004a5740();
    thunk_FUN_004995c0();
    DAT_005581b4 = 0;
    thunk_FUN_0049e530();
    thunk_FUN_0044e010();
  }
  thunk_FUN_00448220();
  return;
}

