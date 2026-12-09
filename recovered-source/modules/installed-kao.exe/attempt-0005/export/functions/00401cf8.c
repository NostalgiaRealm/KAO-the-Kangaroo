/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401cf8 thunk_FUN_00492d00
 * Signature and identifiers may be inferred. Body: 00401cf8-00401cfc
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00492d00(void)

{
  undefined1 auStack_18 [4];
  float fStack_14;
  undefined1 auStack_c [4];
  float fStack_8;
  
  if (DAT_0058cbf4 == -1) {
    DAT_0058cbf4 = thunk_FUN_004960c0(s_particle_okr2_004de6a8,0);
  }
  if (DAT_0058cbf8 == -1) {
    DAT_0058cbf8 = thunk_FUN_004960c0(s_particle_snow_004de698,0);
  }
  if (DAT_0058cc00 == -1) {
    DAT_0058cc00 = thunk_FUN_004960c0(s_particle_smoke_004de684,0);
  }
  if (DAT_0058cc04 == -1) {
    DAT_0058cc04 = thunk_FUN_004960c0(s_particle_dziwna_004de670,0);
  }
  if (DAT_0058cc08 == -1) {
    DAT_0058cc08 = thunk_FUN_004960c0(s_particle_banka_004de65c,0);
  }
  if (DAT_0058cc0c == -1) {
    DAT_0058cc0c = thunk_FUN_004960c0(s_particle_okr2_004de6a8,0);
  }
  if (DAT_0058cc10 == -1) {
    DAT_0058cc10 = thunk_FUN_004960c0(s_particle_star_004de64c,0);
  }
  if (DAT_0058cc30 == -1) {
    DAT_0058cc30 = thunk_FUN_004960c0(s_particle_starb_004de638,0);
  }
  if (DAT_0058cc64 == -1) {
    DAT_0058cc64 = DAT_0058cc10;
  }
  if (DAT_0058cc2c == -1) {
    DAT_0058cc2c = thunk_FUN_004960c0(s_particle_quake_004de624,0);
  }
  if (DAT_0058cc38 == -1) {
    DAT_0058cc38 = DAT_0058cc2c;
  }
  if (DAT_0058cc34 == -1) {
    DAT_0058cc34 = thunk_FUN_004960c0(s_particle_spawara1_004de60c,0);
  }
  if (DAT_0058cc4c == -1) {
    DAT_0058cc4c = thunk_FUN_004960c0(s_particle_lavasprk_004de5f4,0);
  }
  if (DAT_0058cc3c == -1) {
    DAT_0058cc3c = thunk_FUN_004960c0(s_particle_smoke1_004de5e0,0);
  }
  if (DAT_0058cc48 == -1) {
    DAT_0058cc48 = thunk_FUN_004960c0(s_particle_torch_004de5cc,0);
  }
  if (DAT_0058cc4c == -1) {
    DAT_0058cc4c = thunk_FUN_004960c0(s_particle_lavasprk_004de5f4,0);
  }
  if (DAT_0058cc50 == -1) {
    DAT_0058cc50 = thunk_FUN_004960c0(s_particle_flamer_004de5b8,0);
  }
  if (DAT_0058cc58 == -1) {
    DAT_0058cc58 = thunk_FUN_004960c0(s_particle_ripple_004de5a4,0);
  }
  if (DAT_0058ccb0 == -1) {
    DAT_0058ccb0 = thunk_FUN_004960c0(s_particle_pierun_004de590,0);
  }
  if (DAT_0058cc60 == -1) {
    DAT_0058cc60 = thunk_FUN_004960c0(s_particle_showd_004de57c,0);
  }
  if (DAT_0058cc6c == -1) {
    DAT_0058cc6c = thunk_FUN_004960c0(s_particle_explode1_004de564,0);
  }
  if (DAT_004dc87c == -1) {
    DAT_004dc87c = thunk_FUN_004960c0(s_particle_explode2_004de54c,0);
  }
  if (DAT_0058cc70 == -1) {
    DAT_0058cc70 = thunk_FUN_004960c0(s_particle_bomb_004de53c,1);
  }
  if (DAT_0058cc88 == -1) {
    DAT_0058cc88 = thunk_FUN_004960c0(s_particle_laser_004de528,0);
  }
  if (DAT_0058cc90 == -1) {
    DAT_0058cc90 = thunk_FUN_004960c0(s_particle_STAR1_004de514,0);
  }
  if (DAT_005ab00c == -1) {
    DAT_005ab00c = thunk_FUN_00496410(s_particle_shield_shield_msh_004de4f0,&DAT_004de510);
  }
  if (DAT_005aafd0 == -1) {
    DAT_005aafd0 = thunk_FUN_00496390(s_particle_ring_ring_msh_004de4bc,
                                      s_particle_ring_ring_004de4d8,0);
    if (DAT_005aafd0 == -1) {
      DAT_005aafd0 = thunk_FUN_00496390(s_particle_ring_ring_msh_004de4bc,
                                        s_particle_ring_ring_004de4d8,0);
    }
  }
  if (DAT_005ab004 == -1) {
    DAT_005ab004 = thunk_FUN_00496390(s_particle_cross_cross_msh_004de480,
                                      s_particle_cross_ring2_004de4a0,0);
    thunk_FUN_004964a0(DAT_005ab004,auStack_c,auStack_18);
    _DAT_005a99bc = fStack_14 - fStack_8;
  }
  if (DAT_005aafcc == -1) {
    DAT_005aafcc = thunk_FUN_00496390(s_particle_cross_cross_msh_004de480,
                                      s_particle_cross_ring1_004de464,0);
    DAT_0058cc1c = thunk_FUN_004960c0(s_particle_cross_ring1_004de464,0);
    thunk_FUN_004964a0(DAT_005aafcc,auStack_18,auStack_c);
    _DAT_005a99bc = fStack_8 - fStack_14;
    DAT_0058d0f8 = thunk_FUN_0049e5c0(s_engine_prad_004de454,0);
  }
  if (DAT_004dc868 == -1) {
    DAT_004dc868 = thunk_FUN_004960c0(s_particle_snowbord_004de43c,2);
  }
  if (DAT_004dc86c == -1) {
    DAT_004dc86c = thunk_FUN_004960c0(s_particle_smoke_004de684,3);
  }
  if (DAT_004dc878 == -1) {
    DAT_004dc878 = thunk_FUN_004960c0(s_particle_laser1_004de428,0);
  }
  if (DAT_0058cc78 == -1) {
    DAT_0058cc78 = thunk_FUN_004960c0(s_particle_showd_004de57c,0);
  }
  if (DAT_0058cc7c == -1) {
    DAT_0058cc7c = thunk_FUN_004960c0(s_particle_wasser_004de414,2);
  }
  if (DAT_0058cc80 == -1) {
    DAT_0058cc80 = thunk_FUN_004960c0(s_particle_snowmark_004de3fc,3);
  }
  if (DAT_0058cc94 == -1) {
    DAT_0058cc94 = thunk_FUN_004960c0(s_particle_step_004de3ec,2);
  }
  if (DAT_004dc858 == -1) {
    DAT_004dc858 = thunk_FUN_004960c0(s_particle_cross_slizg_004de3d0,0);
  }
  if (DAT_004dc85c == -1) {
    DAT_004dc85c = thunk_FUN_00496390(s_charact_boss5_korek_output_bin_004cf430,
                                      s_charact_boss5_korek_texture_004cf458,0);
  }
  DAT_0058d104 = thunk_FUN_0049e5c0(s_engine_teleport_004de3bc,0);
  DAT_0058d108 = thunk_FUN_0049e5c0(s_engine_quake_004de3ac,0);
  DAT_0058d110 = thunk_FUN_0049e5c0(s_engine_iskry_004de39c,0);
  DAT_0058d130 = thunk_FUN_0049e5c0(s_engine_porazeni_004de388,0);
  DAT_0058d124 = thunk_FUN_0049e5c0(s_engine_lont_004de378,0);
  DAT_0058d124 = thunk_FUN_0049e5c0(s_engine_torch_004de368,0);
  _DAT_0058d0f4 = thunk_FUN_0049e5c0(s_engine_wodospad_004de354,0);
  DAT_0058d134 = thunk_FUN_0049e5c0(s_engine_splash_004db280,0);
  DAT_0058d0e4 = thunk_FUN_0049e5c0(s_engine_babelki_004de340,0);
  DAT_0058d10c = thunk_FUN_0049e5c0(s_engine_coin_004de330,0);
  DAT_0058d0ec = thunk_FUN_0049e5c0(s_engine_punch_004cf258,0);
  DAT_0058d0d0 = thunk_FUN_0049e5c0(s_engine_deszcz_004de320,0);
  _DAT_0058d148 = thunk_FUN_0049e5c0(s_engine_xplode_004de124,0);
  DAT_0058d154 = thunk_FUN_0049e5c0(s_engine_engine_004de310,0);
  DAT_0058d15c = thunk_FUN_0049e5c0(s_engine_snowbord_004de2fc,0);
  DAT_004dc870 = thunk_FUN_0049e5c0(s_engine_serce_004de2ec,0);
  DAT_004dc874 = thunk_FUN_0049e5c0(s_engine_chckpnt_004de2d8,0);
  thunk_FUN_0049e5c0(s_engine_flaga_004de074,0);
  thunk_FUN_0049e5c0(s_engine_skuterk_004de168,0);
  thunk_FUN_0049e5c0(s_engine_cwirki_004de204,0);
  thunk_FUN_0049e5c0(s_engine_bomba_004de134,0);
  thunk_FUN_0049e5c0(s_engine_flamer_004de114,0);
  thunk_FUN_0049e5c0(s_engine_telepb_004de1f4,0);
  thunk_FUN_0049e5c0(s_engine_snowb1_004de1e4,0);
  thunk_FUN_0049e5c0(s_engine_lotnias_004de2c4,0);
  thunk_FUN_0049e5c0(s_engine_lotnia_004de214,0);
  thunk_FUN_0049e5c0(s_engine_glove_004de224,0);
  thunk_FUN_0049e5c0(s_engine_otwsilnk_004de144,0);
  thunk_FUN_0049e5c0(s_engine_silnik_004de158,0);
  thunk_FUN_0049e5c0(s_engine_pglove_004de0cc,0);
  thunk_FUN_0049e5c0(s_engine_coin_big_004de0b8,0);
  thunk_FUN_0049e5c0(s_engine_freeze_004de0a8,0);
  thunk_FUN_0049e5c0(s_engine_qmark_004de098,0);
  thunk_FUN_0049e5c0(s_engine_flaga_004de074,0);
  thunk_FUN_0049e5c0(s_engine_crock_004de18c,0);
  thunk_FUN_0049e5c0(s_engine_korek_004de248,0);
  thunk_FUN_0049e5c0(s_engine_snowbl_004de17c,0);
  thunk_FUN_0049e5c0(s_engine_snowbs_004de19c,0);
  thunk_FUN_0049e5c0(s_engine_snowbj_004de1ac,0);
  thunk_FUN_0049e5c0(s_engine_enter_004cf5d4,0);
  thunk_FUN_0049e5c0(s_engine_appear_004cd680,0);
  thunk_FUN_0049e5c0(s_engine_rekawica_004de234,0);
  thunk_FUN_0049e5c0(s_engine_lavaspark_004de0f0,0);
  thunk_FUN_0049e5c0(s_engine_speedup_004de084,1);
  thunk_FUN_0049e5c0(s_charact_ouch_004ddff8,0);
  thunk_FUN_0049e5c0(s_charact_rozen_004de104,0);
  thunk_FUN_0049e5c0(s_engine_fall_004dc260,1);
  thunk_FUN_0049e5c0(s_engine_push_004db290,1);
  thunk_FUN_0049e5c0(s_engine_splash_004db280,1);
  thunk_FUN_0049e5c0(s_engine_brodzeni_004db26c,1);
  thunk_FUN_0049e5c0(s_engine_impact_004db25c,1);
  DAT_0057fdc8 = thunk_FUN_004960c0(s_particle_star2_004de2b0,0);
  DAT_0057fdd0 = thunk_FUN_004960c0(s_particle_star3_004de29c,0);
  DAT_0057fde8 = thunk_FUN_004960c0(s_particle_star4_004de288,0);
  DAT_0057fdf0 = thunk_FUN_004960c0(s_particle_star5_004de274,0);
  return;
}

