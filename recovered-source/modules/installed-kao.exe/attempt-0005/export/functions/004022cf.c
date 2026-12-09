/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004022cf thunk_FUN_0040d160
 * Signature and identifiers may be inferred. Body: 004022cf-004022d3
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_0040d160(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined1 uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  char *pcVar10;
  undefined4 *puVar11;
  char *pcVar12;
  undefined1 auStack_6a0 [8];
  int iStack_698;
  undefined4 uStack_694;
  undefined4 uStack_690;
  undefined4 uStack_68c;
  undefined4 uStack_688;
  uint uStack_684;
  undefined4 uStack_680;
  int iStack_67c;
  undefined4 uStack_678;
  undefined4 uStack_674;
  undefined4 uStack_670;
  char acStack_66c [32];
  char acStack_64c [64];
  undefined1 auStack_60c [128];
  char acStack_58c [128];
  undefined1 uStack_50c;
  undefined4 uStack_50b;
  undefined1 auStack_48c [1024];
  undefined1 auStack_8c [128];
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c50b7;
  pvStack_c = ExceptionList;
  uStack_50c = 0;
  puVar11 = &uStack_50b;
  for (iVar6 = 0x1f; iVar6 != 0; iVar6 = iVar6 + -1) {
    *puVar11 = 0;
    puVar11 = puVar11 + 1;
  }
  *(undefined2 *)puVar11 = 0;
  iVar9 = param_4 * 0x2e0;
  *(undefined1 *)((int)puVar11 + 2) = 0;
  ExceptionList = &pvStack_c;
  thunk_FUN_0040f450(0);
  uStack_694 = 0;
  uStack_690 = 0;
  uStack_68c = 0;
  uStack_688 = 0;
  uStack_4 = 0;
  FUN_004b364e(auStack_60c,s_WORLD__s__004cdce0,param_3);
  thunk_FUN_004a4b30(auStack_48c,0x400);
  iVar6 = FUN_004b361a(auStack_48c,s_EnemyId____s_004cdcd0,acStack_58c);
  if (iVar6 != 1) {
    thunk_FUN_0042ec60(s_Read_of_enemy_ID_failed___004cdcb0);
  }
  thunk_FUN_004a4b30(auStack_48c,0x400);
  iVar6 = FUN_004b361a(auStack_48c,s_EnemyName____s_004cdc9c,acStack_66c);
  if (iVar6 != 1) {
    thunk_FUN_0042ec60(s_Read_of_enemy_name_failed___004cdc78);
  }
  if (((acStack_66c[0] == 'B') || (acStack_66c[0] == 'b')) &&
     ((acStack_66c[1] == 'O' || (acStack_66c[1] == 'o')))) {
    _DAT_0051f440 = 1;
  }
  else {
    _DAT_0051f440 = 0;
  }
  uVar7 = 0xffffffff;
  pcVar10 = acStack_66c;
  do {
    if (uVar7 == 0) break;
    uVar7 = uVar7 - 1;
    cVar1 = *pcVar10;
    pcVar10 = pcVar10 + 1;
  } while (cVar1 != '\0');
  if (0x10 < ~uVar7 - 1) {
    thunk_FUN_0042ec60(s_Enemy_name___s_exceeds_16_charac_004cdc48,acStack_66c);
  }
  uVar7 = 0xffffffff;
  pcVar10 = acStack_66c;
  do {
    pcVar12 = pcVar10;
    if (uVar7 == 0) break;
    uVar7 = uVar7 - 1;
    pcVar12 = pcVar10 + 1;
    cVar1 = *pcVar10;
    pcVar10 = pcVar12;
  } while (cVar1 != '\0');
  uVar7 = ~uVar7;
  pcVar10 = pcVar12 + -uVar7;
  pcVar12 = &DAT_00513d70 + iVar9;
  for (uVar8 = uVar7 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
    *(undefined4 *)pcVar12 = *(undefined4 *)pcVar10;
    pcVar10 = pcVar10 + 4;
    pcVar12 = pcVar12 + 4;
  }
  for (uVar7 = uVar7 & 3; uVar7 != 0; uVar7 = uVar7 - 1) {
    *pcVar12 = *pcVar10;
    pcVar10 = pcVar10 + 1;
    pcVar12 = pcVar12 + 1;
  }
  thunk_FUN_004a4b30(auStack_48c,0x400);
  FUN_004b361a(auStack_48c,s_Center____f____f____f_004cdc2c,&DAT_00513ca4 + iVar9,
               &DAT_00513ca8 + iVar9,&DAT_00513cac + iVar9);
  thunk_FUN_004a4b30(auStack_48c,0x400);
  FUN_004b361a(auStack_48c,s_Range____f_004cdc1c,&DAT_00513cb0 + iVar9);
  thunk_FUN_004a4b30(auStack_48c,0x400);
  FUN_004b361a(auStack_48c,s_Angle____f_004cdc0c,&DAT_00513c68 + param_4 * 0xb8);
  thunk_FUN_004a4b30(auStack_48c,0x400);
  FUN_004b361a(auStack_48c,s_Flags____d_004cdbfc,&iStack_67c);
  FUN_004b364e(auStack_8c,&DAT_004cdbf4,auStack_60c,&uStack_50c);
  thunk_FUN_004a3970(param_1,param_4);
  if ((char)iStack_67c == '\0') {
    iVar6 = __strcmpi(acStack_58c,&DAT_004cdbec);
    if (iVar6 == 0) {
      uStack_4 = 2;
      thunk_FUN_00473bd0();
      uStack_4 = 0xffffffff;
      if (iStack_698 != 0) {
        thunk_FUN_0040f650(3);
        ExceptionList = pvStack_c;
        return 0;
      }
    }
    else {
      cVar1 = thunk_FUN_0043d5a0(acStack_66c);
      if (cVar1 != '\0') {
        if (iStack_67c == 0) {
          iStack_67c = 0x1e00;
        }
        (&DAT_00513e54)[param_4 * 0xb8] = iStack_67c >> 9;
        FUN_004b364e(auStack_60c,s_charact__s_enemy_def_004cdbd0,acStack_58c);
        thunk_FUN_004737d0(auStack_60c,0,1,1,1);
        *(undefined4 *)(&DAT_00513d8c + iVar9) = 0;
        thunk_FUN_00472950(s_AlphaTexture_004cdbc0,&DAT_00513d8c + iVar9);
        DAT_00513c3c = thunk_FUN_0043b950(acStack_58c,*(undefined4 *)(&DAT_00513d8c + iVar9));
        thunk_FUN_0040cfb0(auStack_6a0,s_Anim_walk_004cdbb4,&DAT_00513cc4 + param_4 * 0xb8,
                           DAT_00513c3c,param_2,1);
        thunk_FUN_0040cfb0(auStack_6a0,s_Anim_attack_004cdba4,&DAT_00513cc8 + iVar9,DAT_00513c3c,
                           param_2,1);
        thunk_FUN_0040cfb0(auStack_6a0,s_Anim_attack_failed_004cdb8c,&DAT_00513ccc + iVar9,
                           DAT_00513c3c,param_2,1);
        thunk_FUN_0040cfb0(auStack_6a0,s_Anim_rand1_004cdb7c,&DAT_00513cd0 + iVar9,DAT_00513c3c,
                           param_2,1);
        thunk_FUN_0040cfb0(auStack_6a0,s_Anim_rand2_004cdb6c,&DAT_00513cd4 + iVar9,DAT_00513c3c,
                           param_2,1);
        thunk_FUN_0040cfb0(auStack_6a0,s_Anim_rand3_004cdb5c,&DAT_00513cd8 + iVar9,DAT_00513c3c,
                           param_2,1);
        thunk_FUN_0040cfb0(auStack_6a0,s_Anim_attack1_004cdb4c,&DAT_00513cdc + iVar9,DAT_00513c3c,
                           param_2,1);
        thunk_FUN_0040cfb0(auStack_6a0,s_Anim_death_004cdb3c,&DAT_00513ce0 + iVar9,DAT_00513c3c,
                           param_2,0);
        uStack_68c = 1;
        *(undefined4 *)(&DAT_00513ce4 + iVar9) = 8;
        *(undefined4 *)(&DAT_00513ce8 + iVar9) = 8;
        *(undefined4 *)(&DAT_00513cec + iVar9) = 8;
        *(undefined4 *)(&DAT_00513cfc + iVar9) = 8;
        *(undefined4 *)(&DAT_00513cf8 + iVar9) = 8;
        *(undefined4 *)(&DAT_00513cf4 + iVar9) = 8;
        *(undefined4 *)(&DAT_00513cf0 + iVar9) = 8;
        *(undefined4 *)(&DAT_00513d00 + iVar9) = 8;
        (&DAT_00513e50)[param_4 * 0xb8] = 0;
        *(undefined4 *)(&DAT_00513e58 + iVar9) = 0x3d4ccccd;
        *(undefined4 *)(&DAT_00513e70 + iVar9) = 1;
        *(undefined4 *)(&DAT_00513ee8 + iVar9) = 0x18;
        *(undefined4 *)(&DAT_00513d94 + iVar9) = 0;
        (&DAT_00513c6c)[param_4 * 0xb8] = 0;
        *(undefined4 *)(&DAT_00513f04 + iVar9) = 1;
        *(undefined4 *)(&DAT_00513d20 + iVar9) = 0;
        (&DAT_00513f18)[param_4 * 0xb8] = 0x42a00000;
        (&DAT_00513f1c)[param_4 * 0xb8] = 0x41800000;
        thunk_FUN_00472950(s_Anim_walk_interpolation_004cdb20,&DAT_00513ce4 + iVar9);
        thunk_FUN_00472950(s_Anim_attack_interpolation_004cdb00,&DAT_00513ce8 + iVar9);
        thunk_FUN_00472950(s_Anim_rand1_interpolation_004cdae0,&DAT_00513cf0 + iVar9);
        thunk_FUN_00472950(s_Anim_rand2_interpolation_004cdac0,&DAT_00513cf4 + iVar9);
        thunk_FUN_00472950(s_Anim_rand3_interpolation_004cdaa0,&DAT_00513cf8 + iVar9);
        thunk_FUN_00472950(s_Anim_attack1_interpolation_004cda80,&DAT_00513cfc + iVar9);
        thunk_FUN_00472950(s_Anim_attack_failed_interpolation_004cda58,&DAT_00513cec + iVar9);
        thunk_FUN_00472950(&DAT_004cda50,&DAT_00513e50 + param_4 * 0xb8);
        thunk_FUN_00472950(s_Use_collisions_004cda3c,&DAT_00513e70 + iVar9);
        thunk_FUN_00472950(s_ShadowSize_004cda2c,&DAT_00513ee8 + iVar9);
        thunk_FUN_00472c30(s_Trace_denis_in_advance_004cda10,&DAT_00513e58 + iVar9);
        thunk_FUN_00472c30(s_Enemy_alternative_range_004cd9f4,&DAT_00513d94 + iVar9);
        thunk_FUN_00472c30(s_Inertia_004cd9e8,&DAT_00513c6c + param_4 * 0xb8);
        thunk_FUN_00472da0(s_Slow_down_turning_004cd9d0,&DAT_00513f04 + iVar9);
        thunk_FUN_00472c30(s_Anim_of_death_speed_004cd9b8,&DAT_00513d20 + iVar9);
        thunk_FUN_00472c30(s_Enemy_height_004cd9a8,&DAT_00513f18 + param_4 * 0xb8);
        thunk_FUN_00472c30(s_Enemy_radius_004cd998,&DAT_00513f1c + param_4 * 0xb8);
        uStack_68c = 0;
        thunk_FUN_00472c30(s_Anim_walk_speed_004cd984,&DAT_00513d04 + param_4 * 0xb8);
        if (*(int *)(&DAT_00513ccc + iVar9) != -1) {
          thunk_FUN_00472c30(s_Anim_attack_failed_speed_004cd964,&DAT_00513d0c + iVar9);
        }
        thunk_FUN_00472c30(s_Anim_rand1_speed_004cd950,&DAT_00513d10 + iVar9);
        thunk_FUN_00472c30(s_Anim_rand2_speed_004cd93c,&DAT_00513d14 + iVar9);
        thunk_FUN_00472c30(s_Anim_rand3_speed_004cd928,&DAT_00513d18 + iVar9);
        thunk_FUN_00472c30(s_Anim_attack_speed_004cd910,&DAT_00513d08 + iVar9);
        thunk_FUN_00472c30(s_Anim_attack1_speed_004cd8f8,&DAT_00513d1c + iVar9);
        thunk_FUN_00472950(s_Time_beetwen_attacks_004cd8dc,&DAT_00513d4c + iVar9);
        uVar3 = __ftol();
        *(undefined4 *)(&DAT_00513d4c + iVar9) = uVar3;
        thunk_FUN_00472950(s_Time_beetwen_reborn_004cd8c4,&DAT_00513d54 + iVar9);
        thunk_FUN_00472c30(s_Enemy_range_004cd8b4,&DAT_00513d48 + iVar9);
        thunk_FUN_00472950(s_Enemy_attack_power_004cd89c,&DAT_00513d58 + param_4 * 0xb8);
        thunk_FUN_00472c30(s_Enemy_attack_range_004cd884,&DAT_00513d90 + iVar9);
        thunk_FUN_00472950(s_Anim_rand_probability_004cd868,&DAT_00513d44 + iVar9);
        thunk_FUN_00472950(s_UseGravity_004cd858,&DAT_00513d60 + param_4 * 0xb8);
        thunk_FUN_00472950(s_EnemyType_004cd84c,&DAT_00513d64 + param_4 * 0xb8);
        thunk_FUN_00472950(s_RandomColor_004cd83c,&DAT_00513da0 + param_4 * 0xb8);
        thunk_FUN_00472950(s_EnemyShadow_004cd82c,&DAT_00513d88 + iVar9);
        thunk_FUN_00472950(s_Out_of_zone_attack_004cd814,&DAT_00513d9c + iVar9);
        thunk_FUN_00472950(s_Time_to_next_attack1_004cd7f8,&DAT_00513d50 + iVar9);
        thunk_FUN_00472950(s_Link_light_004cd7e8,&DAT_00513da8 + param_4 * 0xb8);
        thunk_FUN_00472440(s_Light_color_004cd7d8,&DAT_00513dac + param_4 * 0xb8);
        thunk_FUN_00472c30(s_Light_range_004cd7c8,&DAT_00513db0 + param_4 * 0xb8);
        thunk_FUN_00472950(s_Destroyable_004cd7b8,&DAT_00513e28 + param_4 * 0xb8);
        thunk_FUN_00473140(s_Particle_Class_004cd7a4,acStack_64c);
        uVar3 = __ftol();
        *(undefined4 *)(&DAT_00513d44 + iVar9) = uVar3;
        iVar6 = thunk_FUN_00474ea0(acStack_64c);
        (&DAT_00513db4)[param_4 * 0xb8] = iVar6;
        if (iVar6 < 0) {
          (&DAT_00513e20)[param_4 * 0xb8] = 0xffffffff;
        }
        else {
          thunk_FUN_00473140(s_Particle_Anim_004cd794,acStack_64c);
          iVar4 = __strcmpi(acStack_64c,&DAT_004cd790);
          if (iVar4 == 0) {
            (&DAT_00513e20)[param_4 * 0xb8] = 0xfffffffe;
          }
          else {
            thunk_FUN_0040cfb0(auStack_6a0,s_Particle_Anim_004cd794,&DAT_00513e20 + param_4 * 0xb8,
                               DAT_00513c3c,param_2,1);
          }
          thunk_FUN_00472950(s_Emiter_Param1_004cd780,&DAT_00513dec + iVar9);
          thunk_FUN_00472950(s_Emiter_Param2_004cd770,&DAT_00513df0 + iVar9);
          thunk_FUN_00472950(s_Emiter_Param3_004cd760,&DAT_00513df4 + iVar9);
          thunk_FUN_00472950(s_Emiter_Param4_004cd750,&DAT_00513df8 + iVar9);
          thunk_FUN_00472fd0(s_Emiter_Min_004cd740,&DAT_00513e38 + iVar9);
          thunk_FUN_00472fd0(s_Emiter_Max_004cd730,&DAT_00513e44 + iVar9);
          thunk_FUN_00472440(s_Emiter_Color_004cd720,&DAT_00513dfc + iVar9);
        }
        thunk_FUN_00473bd0();
        DAT_00513bd0 = thunk_FUN_0043bac0(DAT_00513c3c,param_4,(&DAT_00513da8)[param_4 * 0xb8],iVar6
                                          ,&DAT_00513db8 + iVar9,&DAT_00513e38 + iVar9,
                                          &DAT_00513e44 + iVar9);
        (&DAT_00513c40)[param_4 * 0xb8] = DAT_00513c3c;
        (&DAT_00513c44)[param_4 * 0xb8] = DAT_00513bd0;
        thunk_FUN_004a3ca0(0,0);
        thunk_FUN_004a34b0(&uStack_678,0,1,0,param_4);
        *(undefined4 *)(&DAT_00513c5c + param_4 * 0x170) = 0;
        (&DAT_00513c9c)[param_4 * 0xb8] = 0;
        (&DAT_00513c48)[param_4 * 0xb8] = uStack_678;
        *(undefined4 *)(&DAT_00513c54 + param_4 * 0x170) = 0;
        *(undefined4 *)(&DAT_00513c58 + param_4 * 0x170) = 0;
        (&DAT_00513c4c)[param_4 * 0xb8] = uStack_674;
        (&DAT_00513c64)[param_4 * 0xb8] = (&DAT_00513c68)[param_4 * 0xb8];
        uVar3 = (&DAT_00513cc4)[param_4 * 0xb8];
        (&DAT_00513c50)[param_4 * 0xb8] = uStack_670;
        (&DAT_00513c60)[param_4 * 0xb8] = 0x3f800000;
        (&DAT_00513c98)[param_4 * 0xb8] = 0;
        (&DAT_00513ca0)[iVar9] = 1;
        (&DAT_00513c70)[param_4 * 0xb8] = uVar3;
        (&DAT_00513c7c)[param_4 * 0xb8] = uVar3;
        (&DAT_00513e68)[param_4 * 0xb8] = 0;
        (&DAT_00513e6c)[param_4 * 0xb8] = 0;
        (&DAT_00513c80)[param_4 * 0xb8] = 0;
        (&DAT_00513c8c)[param_4 * 0xb8] = 0;
        (&DAT_00513c90)[param_4 * 0xb8] = 0;
        (&DAT_00513c74)[param_4 * 0xb8] = 0;
        (&DAT_00513c94)[param_4 * 0xb8] = 100;
        (&DAT_00513cb4)[param_4 * 0xb8] = (&DAT_00513d04)[param_4 * 0xb8];
        (&DAT_00513cb8)[param_4 * 0xb8] = 0;
        (&DAT_00513cbc)[param_4 * 0xb8] = 0;
        (&DAT_00513cc0)[param_4 * 0xb8] = 0;
        uStack_680 = 0;
        uVar7 = DAT_004cd5b8 * -0x44bf19b2;
        uStack_684 = uVar7 >> 0x10;
        iVar6 = __ftol();
        DAT_004cd5b8 = uVar7 + 7 + iVar6;
        (&DAT_00513d68)[param_4 * 0xb8] = iVar6;
        (&DAT_00513d6c)[param_4 * 0xb8] = 0x3f800000;
        (&DAT_00513d80)[param_4 * 0xb8] = 3;
        (&DAT_00513d84)[param_4 * 0xb8] = 0xff;
        if ((&DAT_00513da0)[param_4 * 0xb8] == 0) {
          (&DAT_00513da4)[param_4 * 0xb8] = 0xffffffff;
        }
        else {
          uStack_680 = 0;
          uVar7 = DAT_004cd5b8 * -0x44bf19b2;
          uStack_684 = uVar7 >> 0x10;
          iVar6 = __ftol();
          DAT_004cd5b8 = uVar7 + 7 + iVar6;
          switch(iVar6) {
          case 0:
            uVar5 = 0xff;
            uStack_684 = CONCAT31(uStack_684._1_3_,0x80);
            uVar2 = 0x80;
            break;
          case 1:
            uVar2 = 0x80;
            uStack_684 = CONCAT31(uStack_684._1_3_,0xff);
            uVar5 = 0x80;
            break;
          case 2:
            uStack_684 = CONCAT31(uStack_684._1_3_,0x80);
            uVar5 = 0x80;
            uVar2 = 0xff;
            break;
          case 3:
            uStack_684 = CONCAT31(uStack_684._1_3_,0xff);
            uVar5 = 0xff;
            uVar2 = 0x80;
            break;
          case 4:
            uVar2 = 0xff;
            uVar5 = 0xff;
            uStack_684 = CONCAT31(uStack_684._1_3_,0x80);
            break;
          case 5:
            uVar2 = 0xff;
            uStack_684 = CONCAT31(uStack_684._1_3_,0xff);
            uVar5 = 0x80;
            break;
          default:
            uStack_684 = CONCAT31(uStack_684._1_3_,0x40);
            uVar2 = 0x80;
            uVar5 = 0xff;
          }
          (&DAT_00513da4)[param_4 * 0xb8] = (uint)CONCAT11(uVar5,uVar2) << 8 | uStack_684 & 0xff;
        }
        thunk_FUN_0043c590((&DAT_00513c44)[param_4 * 0xb8],*(undefined4 *)(&DAT_00513d88 + iVar9),
                           (float)*(int *)(&DAT_00513ee8 + iVar9));
        _DAT_00513bec = (&DAT_00513c54)[param_4 * 0x170] << 3;
        _DAT_00513bee = ((&DAT_00513c58)[param_4 * 0x170] + 0x1000) * 8;
        _DAT_00513bf0 = (&DAT_00513c5c)[param_4 * 0x170] << 3;
        _DAT_00513c1c = (&DAT_00513c48)[param_4 * 0xb8];
        _DAT_00513c20 = (&DAT_00513c4c)[param_4 * 0xb8];
        _DAT_00513c24 = (&DAT_00513c50)[param_4 * 0xb8];
        _DAT_00513c2c = (&DAT_00513c60)[param_4 * 0xb8];
        _DAT_00513be8 = 0x24;
        thunk_FUN_0043bdb0((&DAT_00513c44)[param_4 * 0xb8],&DAT_00513be8);
        (&DAT_00513e9c)[param_4 * 0xb8] = 0xffffffff;
        (&DAT_00513e98)[param_4 * 0xb8] = 0xffffffff;
        (&DAT_00513e94)[param_4 * 0xb8] = 0xffffffff;
        (&DAT_00513e90)[param_4 * 0xb8] = 0xffffffff;
        (&DAT_00513e8c)[param_4 * 0xb8] = 0xffffffff;
        uStack_4 = 4;
        thunk_FUN_00473bd0();
        uStack_4 = 0xffffffff;
        if (iStack_698 != 0) {
          FUN_004b3526(iStack_698,0x10,*(undefined4 *)(iStack_698 + -4),thunk_FUN_0040e270);
          thunk_FUN_0049a740(iStack_698 + -4,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
        }
        ExceptionList = pvStack_c;
        return 1;
      }
      uStack_4 = 3;
      thunk_FUN_00473bd0();
      uStack_4 = 0xffffffff;
      if (iStack_698 != 0) {
        thunk_FUN_0040f650(3);
      }
    }
  }
  else {
    uStack_4 = 1;
    thunk_FUN_00473bd0();
    uStack_4 = 0xffffffff;
    if (iStack_698 != 0) {
      thunk_FUN_0040f650(3);
      ExceptionList = pvStack_c;
      return 0;
    }
  }
  ExceptionList = pvStack_c;
  return 0;
}

