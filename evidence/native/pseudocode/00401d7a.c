// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401d7a

/* WARNING: Removing unreachable block (ram,0x00462090) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00461220(void)

{
  char cVar1;
  undefined4 uVar2;
  char *pcVar3;
  int iVar4;
  undefined *puVar5;
  char *pcVar6;
  int iVar7;
  undefined4 extraout_EDX;
  undefined4 *puVar8;
  float10 fVar9;
  undefined8 uVar10;
  
  if (DAT_0055b07c == 0) {
    DAT_00578d24 = 0x497423f0;
    DAT_00578d28 = 0x497423f0;
    DAT_00578d2c = 0x497423f0;
    return;
  }
  thunk_FUN_0042ebd0(s_Load__denis__004dc270);
  DAT_005669a4 = thunk_FUN_0049e5c0(s_engine_fall_004dc260,1);
  puVar8 = &DAT_00565d5c;
  for (iVar7 = 100; iVar7 != 0; iVar7 = iVar7 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  puVar8 = &DAT_00578c98;
  for (iVar7 = 0x19; iVar7 != 0; iVar7 = iVar7 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  puVar8 = &DAT_00566bcc;
  for (iVar7 = 0x19; iVar7 != 0; iVar7 = iVar7 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  puVar8 = &DAT_0056624c;
  for (iVar7 = 400; iVar7 != 0; iVar7 = iVar7 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  puVar8 = &DAT_00565ad4;
  for (iVar7 = 100; iVar7 != 0; iVar7 = iVar7 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  if (DAT_00559c9c == 0) {
    thunk_FUN_0040fb60(&DAT_005660d0,s_charact_denis_win_output_bin_004dc068,
                       s_charact_denis_win_texture_004dc08c,0);
    thunk_FUN_0045a660(&DAT_005661e0,&DAT_005660d0,s_charact__004d0b8c,
                       s_charact_denis_win_sound_def_004dc044);
    thunk_FUN_0040fb60(&DAT_00565968,s_charact_angel_output_bin_004dc1c0,
                       s_charact_angel_texture_004dc1e0,0);
    thunk_FUN_0045a660(&DAT_005661f8,&DAT_00565968,s_charact__004d0b8c,
                       s_charact_angel_sound_def_004dc1a4);
    thunk_FUN_0040fb60(&DAT_00565c80,s_charact_denis_win_cosmos_output__004dc018,0,0);
    uVar2 = thunk_FUN_00415b30(&DAT_005660d0);
    thunk_FUN_00415af0(&DAT_00565c80,uVar2);
    thunk_FUN_0040fb60(&DAT_00565ef8,s_charact_denis_win_bottle_output__004dbfec,0,0);
    uVar2 = thunk_FUN_00415b30(&DAT_005660d0);
    thunk_FUN_00415af0(&DAT_00565ef8,uVar2);
    thunk_FUN_0040fb60(&DAT_00566a80,s_charact_denis_win_glove_output_b_004dbf98,
                       s_charact_denis_win_glove_texture_004dbfc4,0);
  }
  else {
    thunk_FUN_0040fb60(&DAT_005660d0,s_charact_denis_dc_output_bin_004dc21c,
                       s_charact_denis_dc_texture_004dc240,0);
    thunk_FUN_0045a660(&DAT_005661e0,&DAT_005660d0,s_charact__004d0b8c,
                       s_charact_denis_dc_sound_def_004dc1fc);
    thunk_FUN_0040fb60(&DAT_00565968,s_charact_angel_output_bin_004dc1c0,
                       s_charact_angel_texture_004dc1e0,0);
    thunk_FUN_0045a660(&DAT_005661f8,&DAT_00565968,s_charact__004d0b8c,
                       s_charact_angel_sound_def_004dc1a4);
    thunk_FUN_0040fb60(&DAT_00565c80,s_charact_denis_dc_cosmos_output_b_004dc150,
                       s_charact_denis_dc_cosmos_texture_004dc17c,0);
    thunk_FUN_0040fb60(&DAT_00565ef8,s_charact_denis_dc_bottle_output_b_004dc0fc,
                       s_charact_denis_dc_bottle_texture_004dc128,0);
    thunk_FUN_0040fb60(&DAT_00566a80,s_charact_denis_dc_glove_output_bi_004dc0ac,
                       s_charact_denis_dc_glove_texture_004dc0d4,0);
  }
  thunk_FUN_0045a960(&DAT_005661e0);
  thunk_FUN_0045abb0(&DAT_00565a40,&DAT_005661e0);
  thunk_FUN_0045b020(&DAT_00565a40,0,0x47c35000);
  thunk_FUN_0045a960(&DAT_005661f8);
  thunk_FUN_0045abb0(&DAT_00566a50,&DAT_005661f8);
  thunk_FUN_0045b020(&DAT_00566a50,0,0x47c35000);
  uVar2 = thunk_FUN_00415b30(&DAT_00565968);
  thunk_FUN_00415b10(&DAT_00565968,uVar2);
  thunk_FUN_00415d50(&DAT_00565968,0);
  DAT_00578d6c = thunk_FUN_00413dd0(&DAT_00565968,0);
  iVar7 = thunk_FUN_00413e00(&DAT_00565c80);
  if (iVar7 < 2) {
    thunk_FUN_0042ec60(s_denis__cosmos_must_have_2_anims_004dbf70);
  }
  iVar7 = thunk_FUN_00413e00(&DAT_00565ef8);
  if (iVar7 < 2) {
    thunk_FUN_0042ec60(s_denis__bottle_must_have_2_anims_004dbf48);
  }
  thunk_FUN_00415ad0(&DAT_005660d0,DAT_005660e0);
  DAT_00565a9c = thunk_FUN_00413e00(&DAT_005660d0);
  if (100 < DAT_00565a9c) {
    thunk_FUN_0042ec60(s_NIN__too_many_animations__004dbf28);
  }
  iVar7 = 0;
  if (0 < DAT_00565a9c) {
    do {
      uVar2 = thunk_FUN_00413dd0(&DAT_005660d0,iVar7);
      (&DAT_00565d5c)[iVar7] = uVar2;
      uVar2 = thunk_FUN_00413e20(&DAT_005660d0,iVar7);
      (&DAT_00565ad4)[iVar7] = uVar2;
      iVar7 = iVar7 + 1;
    } while (iVar7 < DAT_00565a9c);
  }
  pcVar3 = s_charact_denis_dc_anim3_def_004dbf08;
  if (DAT_00559c9c == 0) {
    pcVar3 = s_charact_denis_win_anim3_def_004dbee4;
  }
  thunk_FUN_0045e160(pcVar3);
  uVar2 = thunk_FUN_0045edc0(s_JmpTimeOut_004dbed4,1);
  iVar7 = FUN_004b31fd(uVar2);
  DAT_00569c80 = iVar7 << 2;
  if (DAT_00569c80 < 1) {
    thunk_FUN_0042ec60(s_ANIMDEF__Invalid__JmpTimeOut__pa_004dbea8);
  }
  uVar2 = thunk_FUN_0045edc0(s_EyesTimeMin_004dbe98,1);
  iVar7 = FUN_004b31fd(uVar2);
  DAT_00565d54 = iVar7 << 2;
  uVar2 = thunk_FUN_0045edc0(s_EyesTimeMax_004dbe88,1);
  iVar7 = FUN_004b31fd(uVar2);
  DAT_00565c74 = iVar7 * 4;
  if ((DAT_00565d54 < 1) || (DAT_00565c74 < DAT_00565d54)) {
    thunk_FUN_0042ec60(s_ANIMDEF__Invalid__EyesTimeMax____004dbe48);
  }
  iVar7 = 0;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,&DAT_004dbe40);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        uVar2 = puVar8[1];
        goto LAB_00461643;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,&DAT_004dbe40);
  }
  uVar2 = 0;
LAB_00461643:
  DAT_005658e4 = thunk_FUN_00413ec0(&DAT_005660d0,uVar2);
  if (DAT_005658e4 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__Eye1__bone___s__not_fou_004dbdfc,uVar2);
  }
  iVar7 = 0;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,&DAT_004dbdf4);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        uVar2 = puVar8[1];
        goto LAB_004616eb;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,&DAT_004dbdf4);
  }
  uVar2 = 0;
LAB_004616eb:
  DAT_005658e8 = thunk_FUN_00413ec0(&DAT_005660d0,uVar2);
  if (DAT_005658e8 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__Eye2__bone___s__not_fou_004dbdb0,uVar2);
  }
  iVar7 = thunk_FUN_0045edc0(s_CloseEyes_004dbda4,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_CloseEyes_004dbda4,iVar7);
    }
  }
  DAT_0056594c = iVar4;
  uVar2 = thunk_FUN_0045edc0(s_GravityDelta_004dbd94,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_00566a30 = (float)fVar9;
  if (fVar9 < (float10)_DAT_004c7280) {
    thunk_FUN_0042ec60(s_ANIMDEF__Invalid__GravityDelta__p_004dbd64);
  }
  uVar2 = thunk_FUN_0045edc0(s_GravityLinear_004dbd54,1);
  DAT_00565908 = FUN_004b31fd(uVar2);
  if ((DAT_00565908 != 0) && (DAT_00565908 != 1)) {
    thunk_FUN_0042ec60(s_ANIMDEF__Invalid__GravityLinear__004dbd24);
  }
  uVar2 = thunk_FUN_0045edc0(s_GravityNOGNDMinH_004dbd10,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_00569c90 = (float)fVar9;
  if (fVar9 <= (float10)_DAT_004c7280) {
    thunk_FUN_0042ec60(s_ANIMDEF__Invalid__GravityNoGroun_004dbcd8);
  }
  uVar2 = thunk_FUN_0045edc0(s_GravityTimeGNDHI_004dbcc4,1);
  iVar7 = FUN_004b31fd(uVar2);
  DAT_00565c7c = iVar7 << 2;
  uVar2 = thunk_FUN_0045edc0(s_GravityTimeGNDLO_004dbcb0,1);
  iVar7 = FUN_004b31fd(uVar2);
  DAT_00565ad0 = iVar7 * 4;
  if ((DAT_00565ad0 < 0) || (DAT_00565c7c <= DAT_00565ad0)) {
    thunk_FUN_0042ec60(s_ANIMDEF__Invalid__GravityTimeGND_004dbc64);
  }
  uVar2 = thunk_FUN_0045edc0(s_StrafeSpeed_004dbc54,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  DAT_00566a24 = (float)fVar9;
  if (fVar9 < (float10)_DAT_004c7280) {
    thunk_FUN_0042ec60(s_Invalid__StrafeSpeed__param__004dbc30);
  }
  uVar2 = thunk_FUN_0045edc0(s_ForwardSpeed_004dbc20,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  DAT_00566b60 = (float)fVar9;
  if (fVar9 < (float10)_DAT_004c7280) {
    thunk_FUN_0042ec60(s_Invalid__ForwardSpeed__param__004dbbfc);
  }
  uVar2 = thunk_FUN_0045edc0(s_BackwardSpeed_004dbbec,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  DAT_00565fe8 = (float)fVar9;
  if (fVar9 < (float10)_DAT_004c7280) {
    thunk_FUN_0042ec60(s_Invalid__BackwardSpeed__param__004dbbc4);
  }
  uVar2 = thunk_FUN_0045edc0(s_TurnSpeed_004dbbb8,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  if ((fVar9 < (float10)_DAT_004c7280) || ((float)_DAT_004c7258 <= (float)fVar9)) {
    thunk_FUN_0042ec60(s_Invalid__TurnSpeed__param__004dbb98);
  }
  _DAT_00566bbc = __ftol();
  _DAT_00566bbc = _DAT_00566bbc & 0xffff;
  iVar7 = thunk_FUN_0045edc0(s_StopAnim_004dbb8c,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_StopAnim_004dbb8c,iVar7);
    }
  }
  DAT_00565fe0 = iVar4;
  thunk_FUN_00460e80(s_IdleAnims_004dbb80,iVar4);
  uVar2 = thunk_FUN_0045edc0(s_IdleCountMin_004dbb70,1);
  DAT_00569c84 = FUN_004b31fd(uVar2);
  uVar2 = thunk_FUN_0045edc0(s_IdleCountMax_004dbb60,1);
  DAT_00578d04 = FUN_004b31fd(uVar2);
  if ((DAT_00569c84 < 1) || (DAT_00578d04 < DAT_00569c84)) {
    thunk_FUN_0042ec60(s_ANIMDEF__Invalid__IdleCountMin___004dbb1c);
  }
  uVar2 = thunk_FUN_0045edc0(s_IdleNumIFrames_004dbb08,1);
  DAT_00566bac = FUN_004b31fd(uVar2);
  if (DAT_00566bac < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__Invalid__IdleNumIFrames_004dbad4);
  }
  uVar2 = thunk_FUN_0045edc0(s_CDLoSphereRad_004dbac4,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  DAT_005669a8 = (float)fVar9;
  uVar2 = thunk_FUN_0045edc0(s_CDLoSphereY_004dbab4,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_00565940 = (float)fVar9;
  uVar2 = thunk_FUN_0045edc0(s_CDHiSphereRad_004dbaa4,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  DAT_00565a8c = (float)fVar9;
  uVar2 = thunk_FUN_0045edc0(s_CDHiSphereY_004dba94,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_0056623c = (float)fVar9;
  iVar7 = thunk_FUN_0045edc0(s_Attack1Ani_004dba84,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_Attack1Ani_004dba84,iVar7);
    }
  }
  DAT_005658ec = iVar4;
  uVar2 = thunk_FUN_0045edc0(s_Attack1Frm_004dba74,1);
  iVar7 = FUN_004b31fd(uVar2);
  if ((iVar7 < 0) || ((int)(&DAT_00565d5c)[iVar4] <= iVar7)) {
    thunk_FUN_0042ec60(s_ANIMDEF___s_out_of_range__004db0a8,s_Attack1Frm_004dba74);
  }
  DAT_00566c3c = iVar7;
  iVar7 = thunk_FUN_0045edc0(s_Attack2Ani_004dba64,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_Attack2Ani_004dba64,iVar7);
    }
  }
  DAT_00569c88 = iVar4;
  uVar2 = thunk_FUN_0045edc0(s_Attack2Frm_004dba54,1);
  iVar7 = FUN_004b31fd(uVar2);
  if ((iVar7 < 0) || ((int)(&DAT_00565d5c)[iVar4] <= iVar7)) {
    thunk_FUN_0042ec60(s_ANIMDEF___s_out_of_range__004db0a8,s_Attack2Frm_004dba54);
  }
  DAT_00566b7c = iVar7;
  iVar7 = thunk_FUN_0045edc0(s_Attack3Ani_004dba44,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_Attack3Ani_004dba44,iVar7);
    }
  }
  DAT_00566c78 = iVar4;
  uVar2 = thunk_FUN_0045edc0(s_Attack3Frm_004dba34,1);
  iVar7 = FUN_004b31fd(uVar2);
  if ((iVar7 < 0) || ((int)(&DAT_00565d5c)[iVar4] <= iVar7)) {
    thunk_FUN_0042ec60(s_ANIMDEF___s_out_of_range__004db0a8,s_Attack3Frm_004dba34);
  }
  DAT_00566a78 = iVar7;
  uVar2 = thunk_FUN_0045edc0(s_Attack3PosX_004dba24,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_005669bc = (float)fVar9;
  uVar2 = thunk_FUN_0045edc0(s_Attack3PosY_004dba14,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_005669c0 = (float)fVar9;
  uVar2 = thunk_FUN_0045edc0(s_Attack3PosZ_004dba04,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_005669c4 = (float)fVar9;
  iVar7 = thunk_FUN_0045edc0(s_PainFAni_004db9f8,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_PainFAni_004db9f8,iVar7);
    }
  }
  DAT_00565aa4 = iVar4;
  iVar7 = thunk_FUN_0045edc0(s_PainBAni_004db9ec,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_PainBAni_004db9ec,iVar7);
    }
  }
  DAT_00566b58 = iVar4;
  uVar2 = thunk_FUN_0045edc0(s_PainNumIFrames_004db9d8,1);
  DAT_00566a38 = FUN_004b31fd(uVar2);
  if (DAT_00566a38 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__PainNumIFrames_004db9a4);
  }
  uVar2 = thunk_FUN_0045edc0(s_AngelLoopStart_004db990,1);
  DAT_00578d70 = FUN_004b31fd(uVar2);
  if (((int)DAT_00578d70 < 0) && (DAT_00578d6c <= DAT_00578d70)) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__AngelLoopStart_004db95c);
  }
  uVar2 = thunk_FUN_0045edc0(s_AngelCameraRotTime_004db944,1);
  DAT_00578d74 = FUN_004b31fd(uVar2);
  if (DAT_00578d74 < 1) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__AngelCameraRot_004db90c);
  }
  iVar7 = thunk_FUN_0045edc0(s_DeathAni_004db900,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_DeathAni_004db900,iVar7);
    }
  }
  DAT_00565ffc = iVar4;
  uVar2 = thunk_FUN_0045edc0(s_DeathNumIFrames_004db8ec,1);
  DAT_00565a28 = FUN_004b31fd(uVar2);
  if (DAT_00565a28 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__PainNumIFrames_004db9a4);
  }
  uVar2 = thunk_FUN_0045edc0(s_FloorChangeIFrames_004db8d4,1);
  DAT_00566190 = FUN_004b31fd(uVar2);
  if (DAT_00566190 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__FloorChangeIFr_004db89c);
  }
  iVar7 = 0;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,&DAT_004db894);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        uVar2 = puVar8[1];
        goto LAB_00461e12;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,&DAT_004db894);
  }
  uVar2 = 0;
LAB_00461e12:
  DAT_00565a30 = thunk_FUN_00413ec0(&DAT_005660d0,uVar2);
  if (DAT_00565a30 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__Head__bone___s__not_fou_004db868,uVar2);
  }
  iVar7 = 0;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,s_BottleBone_004db858);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        uVar2 = puVar8[1];
        goto LAB_00461eba;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,s_BottleBone_004db858);
  }
  uVar2 = 0;
LAB_00461eba:
  DAT_00566194 = thunk_FUN_00413ec0(&DAT_005660d0,uVar2);
  if (DAT_00566194 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__BottleBone__bone___s__n_004db824,uVar2);
  }
  iVar7 = 0;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,s_RHand_004db81c);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        uVar2 = puVar8[1];
        goto LAB_00461f28;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,s_RHand_004db81c);
  }
  uVar2 = 0;
LAB_00461f28:
  _DAT_00566b5c = thunk_FUN_00413ec0(&DAT_005660d0,uVar2);
  if (_DAT_00566b5c < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__RHand__bone___s__not_fo_004db7f0,uVar2);
  }
  iVar7 = 0;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,s_LHand_004db7e8);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        uVar2 = puVar8[1];
        goto LAB_00461fd0;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,s_LHand_004db7e8);
  }
  uVar2 = 0;
LAB_00461fd0:
  _DAT_005669c8 = thunk_FUN_00413ec0(&DAT_005660d0,uVar2);
  if (_DAT_005669c8 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__LHand__bone___s__not_fo_004db7bc,uVar2);
  }
  uVar10 = thunk_FUN_0045edc0(s_EdgeCatchAni_004db7ac,1);
  iVar7 = (int)uVar10;
  if (iVar7 == 0) {
    uVar10 = CONCAT44((int)((ulonglong)uVar10 >> 0x20),0xffffffff);
  }
  else {
    uVar10 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if ((int)uVar10 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_EdgeCatchAni_004db7ac,iVar7);
      uVar10 = CONCAT44(extraout_EDX,(int)uVar10);
    }
  }
  DAT_00566240 = (undefined4)uVar10;
  puVar5 = (undefined *)
           thunk_FUN_0045edc0(s_EdgeHangAni_004db794,(uint)((ulonglong)uVar10 >> 0x20) & 0xffffff00)
  ;
  if (puVar5 == (undefined *)0x0) {
    puVar5 = &DAT_004db7a4;
  }
  iVar7 = thunk_FUN_00413e50(&DAT_005660d0,puVar5);
  if (iVar7 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_EdgeHangAni_004db794,puVar5);
  }
  _DAT_00566c40 = 0;
  DAT_005661d4 = iVar7;
  uVar2 = thunk_FUN_0045edc0(s_EdgeCatchY_004db784,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_00566c44 = (float)fVar9;
  uVar2 = thunk_FUN_0045edc0(s_EdgeCatchZ_004db774,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_00566c48 = (float)-fVar9;
  uVar2 = thunk_FUN_0045edc0(s_EdgeCatchNumIFrames_004db75c,1);
  DAT_0056689c = FUN_004b31fd(uVar2);
  if (DAT_0056689c < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__EdgeCatchNumIF_004db724);
  }
  iVar7 = thunk_FUN_0045edc0(s_PushAni_004db718,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_PushAni_004db718,iVar7);
    }
  }
  DAT_00566244 = iVar4;
  uVar2 = thunk_FUN_0045edc0(s_PushNumIFrames_004db704,1);
  DAT_00565fe4 = FUN_004b31fd(uVar2);
  if (DAT_00565fe4 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__PushNumIFrames_004db6d0);
  }
  pcVar3 = (char *)thunk_FUN_0045edc0(s_NoGravityAnims_004db6bc,1);
  cVar1 = *pcVar3;
  while (cVar1 != '\0') {
    pcVar6 = _strchr(pcVar3,0x2c);
    if (pcVar6 != (char *)0x0) {
      *pcVar6 = '\0';
    }
    uVar2 = thunk_FUN_0042ef00(pcVar3);
    iVar7 = thunk_FUN_00413e50(&DAT_005660d0,uVar2);
    if (iVar7 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_NoGravityAnims_004db6bc,uVar2
                        );
    }
    *(byte *)((int)&DAT_00578c98 + iVar7) = *(byte *)((int)&DAT_00578c98 + iVar7) | 1;
    if (pcVar6 == (char *)0x0) break;
    pcVar3 = pcVar6 + 1;
    cVar1 = pcVar6[1];
  }
  pcVar3 = (char *)thunk_FUN_0045edc0(s_NoCollisionAnims_004db6a8,1);
  cVar1 = *pcVar3;
  while (cVar1 != '\0') {
    pcVar6 = _strchr(pcVar3,0x2c);
    if (pcVar6 != (char *)0x0) {
      *pcVar6 = '\0';
    }
    uVar2 = thunk_FUN_0042ef00(pcVar3);
    iVar7 = thunk_FUN_00413e50(&DAT_005660d0,uVar2);
    if (iVar7 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_NoCollisionAnims_004db6a8,
                         uVar2);
    }
    *(byte *)((int)&DAT_00578c98 + iVar7) = *(byte *)((int)&DAT_00578c98 + iVar7) | 2;
    if (pcVar6 == (char *)0x0) break;
    pcVar3 = pcVar6 + 1;
    cVar1 = pcVar6[1];
  }
  pcVar3 = (char *)thunk_FUN_0045edc0(s_NoGndXAnims_004db698,1);
  cVar1 = *pcVar3;
  while (cVar1 != '\0') {
    pcVar6 = _strchr(pcVar3,0x2c);
    if (pcVar6 != (char *)0x0) {
      *pcVar6 = '\0';
    }
    uVar2 = thunk_FUN_0042ef00(pcVar3);
    iVar7 = thunk_FUN_00413e50(&DAT_005660d0,uVar2);
    if (iVar7 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_NoGndXAnims_004db698,uVar2);
    }
    *(byte *)((int)&DAT_00578c98 + iVar7) = *(byte *)((int)&DAT_00578c98 + iVar7) | 4;
    if (pcVar6 == (char *)0x0) break;
    pcVar3 = pcVar6 + 1;
    cVar1 = pcVar6[1];
  }
  uVar2 = thunk_FUN_0045edc0(s_NoGnd1Time_004db688,1);
  DAT_00578cfc = FUN_004b31fd(uVar2);
  uVar2 = thunk_FUN_0045edc0(s_NoGnd2Time_004db678,1);
  DAT_00565aa0 = FUN_004b31fd(uVar2);
  uVar2 = thunk_FUN_0045edc0(s_NoGnd3Time_004db668,1);
  DAT_0056619c = FUN_004b31fd(uVar2);
  if (DAT_00578cfc < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__NoGnd1Time__pa_004db63c);
  }
  if (DAT_00565aa0 < DAT_00578cfc) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__NoGnd2Time__pa_004db610);
  }
  if (DAT_0056619c < DAT_00565aa0) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__NoGnd3Time__pa_004db5e4);
  }
  uVar2 = thunk_FUN_0045edc0(s_EdgeCatchMaxY_004db5d4,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_00565ff8 = (float)fVar9;
  uVar2 = thunk_FUN_0045edc0(s_EdgeCatchMinY_004db5c4,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_005661d8 = (float)fVar9;
  uVar2 = thunk_FUN_0045edc0(s_EdgeCatchDist_004db5b4,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  DAT_00565928 = (float)fVar9;
  uVar2 = thunk_FUN_0045edc0(s_EdgeCatchMinH_004db5a4,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_0056620c = (float)fVar9;
  if (DAT_00565928 <= _DAT_004c7084) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__EdgeCatchDist__004db574);
  }
  uVar2 = thunk_FUN_0045edc0(s_HeadY_004db56c,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_004daadc = (float)fVar9;
  pcVar3 = (char *)thunk_FUN_0045edc0(s_NoEyesAnims_004db55c,1);
  cVar1 = *pcVar3;
  while (cVar1 != '\0') {
    pcVar6 = _strchr(pcVar3,0x2c);
    if (pcVar6 != (char *)0x0) {
      *pcVar6 = '\0';
    }
    uVar2 = thunk_FUN_0042ef00(pcVar3);
    iVar7 = thunk_FUN_00413e50(&DAT_005660d0,uVar2);
    if (iVar7 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_NoEyesAnims_004db55c,uVar2);
    }
    *(byte *)((int)&DAT_00578c98 + iVar7) = *(byte *)((int)&DAT_00578c98 + iVar7) | 8;
    if (pcVar6 == (char *)0x0) break;
    pcVar3 = pcVar6 + 1;
    cVar1 = pcVar6[1];
  }
  iVar7 = thunk_FUN_0045edc0(s_SnowbordAni_004db54c,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_SnowbordAni_004db54c,iVar7);
    }
  }
  DAT_005661d0 = iVar4;
  uVar2 = thunk_FUN_0045edc0(s_Energy_004db544,1);
  DAT_004daad4 = FUN_004b31fd(uVar2);
  if (DAT_004daad4 < 1) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__Energy__param__004db51c);
  }
  uVar2 = thunk_FUN_0045edc0(s_NoHurtTime_004db50c,1);
  DAT_0056621c = FUN_004b31fd(uVar2);
  DAT_00566008 = 1;
  uVar2 = thunk_FUN_0045edc0(s_GorilY_004db504,1);
  FUN_004b4710(uVar2);
  pcVar3 = (char *)thunk_FUN_0045edc0(s_GorilAnims_004db4f4,1);
  cVar1 = *pcVar3;
  while (cVar1 != '\0') {
    pcVar6 = _strchr(pcVar3,0x2c);
    if (pcVar6 != (char *)0x0) {
      *pcVar6 = '\0';
    }
    uVar2 = thunk_FUN_0042ef00(pcVar3);
    iVar7 = thunk_FUN_00413e50(&DAT_005660d0,uVar2);
    if (iVar7 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_GorilAnims_004db4f4,uVar2);
    }
    *(byte *)((int)&DAT_00578c98 + iVar7) = *(byte *)((int)&DAT_00578c98 + iVar7) | 0x10;
    if (pcVar6 == (char *)0x0) break;
    pcVar3 = pcVar6 + 1;
    cVar1 = pcVar6[1];
  }
  uVar2 = thunk_FUN_0045edc0(s_MovingObjMaxDelta_004db4dc,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_0056593c = (float)fVar9;
  uVar2 = thunk_FUN_0045edc0(s_MinimumSpeed_004db4cc,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_00565a64 = (float)fVar9;
  uVar2 = thunk_FUN_0045edc0(s_MaximumSpeed_004db4bc,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_00565fd8 = (float)fVar9;
  uVar2 = thunk_FUN_0045edc0(s_DefaultSpeed_004db4ac,1);
  fVar9 = (float10)FUN_004b4710(uVar2);
  _DAT_00565c68 = (float)fVar9;
  pcVar3 = (char *)thunk_FUN_0045edc0(s_AnimsWithDelay_004db498,1);
  cVar1 = *pcVar3;
  while (cVar1 != '\0') {
    pcVar6 = _strchr(pcVar3,0x2c);
    if (pcVar6 != (char *)0x0) {
      *pcVar6 = '\0';
    }
    uVar2 = thunk_FUN_0042ef00(pcVar3);
    iVar7 = thunk_FUN_00413e50(&DAT_005660d0,uVar2);
    if (iVar7 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_AnimsWithDelay_004db498,uVar2
                        );
    }
    *(byte *)((int)&DAT_00578c98 + iVar7) = *(byte *)((int)&DAT_00578c98 + iVar7) | 0x20;
    if (pcVar6 == (char *)0x0) break;
    pcVar3 = pcVar6 + 1;
    cVar1 = pcVar6[1];
  }
  iVar7 = 0;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,s_LavaHurtEnergy_004db484);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        uVar2 = puVar8[1];
        goto LAB_004626bb;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,s_LavaHurtEnergy_004db484);
  }
  uVar2 = 0;
LAB_004626bb:
  _DAT_00565944 = FUN_004b31fd(uVar2);
  iVar7 = thunk_FUN_0045edc0(s_LavaJumpAnim_004db474,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_LavaJumpAnim_004db474,iVar7);
    }
  }
  DAT_005661bc = iVar4;
  pcVar3 = (char *)thunk_FUN_0045edc0(s_Turn180Anims_004db464,1);
  cVar1 = *pcVar3;
  while (cVar1 != '\0') {
    pcVar6 = _strchr(pcVar3,0x2c);
    if (pcVar6 != (char *)0x0) {
      *pcVar6 = '\0';
    }
    uVar2 = thunk_FUN_0042ef00(pcVar3);
    iVar7 = thunk_FUN_00413e50(&DAT_005660d0,uVar2);
    if (iVar7 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_Turn180Anims_004db464,uVar2);
    }
    *(byte *)((int)&DAT_00578c98 + iVar7) = *(byte *)((int)&DAT_00578c98 + iVar7) | 0x40;
    if (pcVar6 == (char *)0x0) break;
    pcVar3 = pcVar6 + 1;
    cVar1 = pcVar6[1];
  }
  iVar7 = 0;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,s_SplashAni_004db458);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        iVar7 = puVar8[1];
        if (iVar7 == 0) goto LAB_0046283d;
        iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
        if (iVar4 < 0) {
          thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_SplashAni_004db458,iVar7)
          ;
        }
        goto LAB_00462840;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,s_SplashAni_004db458);
  }
LAB_0046283d:
  iVar4 = -1;
LAB_00462840:
  DAT_00565934 = iVar4;
  _DAT_00566c58 = thunk_FUN_00413e50(&DAT_005660d0,&DAT_004db450);
  if (_DAT_00566c58 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__anim___s__not_found__004db42c,&DAT_004db450);
  }
  iVar7 = thunk_FUN_0045edc0(s_LeaveAni_004db420,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_LeaveAni_004db420,iVar7);
    }
  }
  iVar7 = 0;
  DAT_005658fc = iVar4;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,s_LeaveNumIFrames_004db40c);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        uVar2 = puVar8[1];
        goto LAB_0046290b;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,s_LeaveNumIFrames_004db40c);
  }
  uVar2 = 0;
LAB_0046290b:
  DAT_00566a14 = FUN_004b31fd(uVar2);
  if (DAT_00566a14 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF__invalid__LeaveNumIFrame_004db3d8);
  }
  iVar7 = thunk_FUN_0045edc0(s_RStrafeAni_004db3c8,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_RStrafeAni_004db3c8,iVar7);
    }
  }
  DAT_00569c94 = iVar4;
  iVar7 = thunk_FUN_0045edc0(s_LStrafeAni_004db3b8,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_LStrafeAni_004db3b8,iVar7);
    }
  }
  iVar7 = 0;
  DAT_00566220 = iVar4;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,s_RunAni_004db3b0);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        iVar7 = puVar8[1];
        if (iVar7 == 0) goto LAB_00462a66;
        iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
        if (iVar4 < 0) {
          thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_RunAni_004db3b0,iVar7);
        }
        goto LAB_00462a69;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,s_RunAni_004db3b0);
  }
LAB_00462a66:
  iVar4 = -1;
LAB_00462a69:
  DAT_005660a8 = iVar4;
  iVar7 = thunk_FUN_0045edc0(s_BackAni_004db3a4,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_BackAni_004db3a4,iVar7);
    }
  }
  DAT_00565930 = iVar4;
  iVar7 = thunk_FUN_0045edc0(s_ReadyAni_004db398,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_ReadyAni_004db398,iVar7);
    }
  }
  iVar7 = 0;
  DAT_00566c70 = iVar4;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,s_BossDieAni_004db388);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        iVar7 = puVar8[1];
        if (iVar7 == 0) goto LAB_00462b8e;
        iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
        if (iVar4 < 0) {
          thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_BossDieAni_004db388,iVar7
                            );
        }
        goto LAB_00462b91;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,s_BossDieAni_004db388);
  }
LAB_00462b8e:
  iVar4 = -1;
LAB_00462b91:
  DAT_0056595c = iVar4;
  iVar7 = thunk_FUN_0045edc0(s_FallAni_004db37c,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_FallAni_004db37c,iVar7);
    }
  }
  DAT_00566b68 = iVar4;
  iVar7 = thunk_FUN_0045edc0(s_SpeedUpAni_004db36c,1);
  if (iVar7 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = thunk_FUN_00413e50(&DAT_005660d0,iVar7);
    if (iVar4 < 0) {
      thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,s_SpeedUpAni_004db36c,iVar7);
    }
  }
  iVar7 = 0;
  DAT_005669e8 = iVar4;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,s_SpeedUp1Timeout_004db358);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        uVar2 = puVar8[1];
        goto LAB_00462c71;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,s_SpeedUp1Timeout_004db358);
  }
  uVar2 = 0;
LAB_00462c71:
  FUN_004b4710(uVar2);
  DAT_00566a00 = __ftol();
  iVar7 = 0;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c80;
    do {
      iVar4 = __strcmpi((char *)*puVar8,s_SpeedUp2Timeout_004db344);
      if (iVar4 == 0) {
        if (puVar8[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar8[2] = 1;
        uVar2 = puVar8[1];
        goto LAB_00462d2b;
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  if (iVar7 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,s_SpeedUp2Timeout_004db344);
  }
  uVar2 = 0;
LAB_00462d2b:
  FUN_004b4710(uVar2);
  DAT_00566000 = __ftol();
  iVar7 = 0;
  if (0 < DAT_00566248) {
    puVar8 = &DAT_00566c84;
    do {
      if (puVar8[1] == 0) {
        thunk_FUN_0042ec60(s_ANIMDEF__unused_key___s__with_va_004db310,puVar8[-1],*puVar8);
      }
      iVar7 = iVar7 + 1;
      puVar8 = puVar8 + 3;
    } while (iVar7 < DAT_00566248);
  }
  iVar7 = thunk_FUN_00413dd0(&DAT_00565ef8,1);
  if (iVar7 != (&DAT_00565d5c)[DAT_00565934]) {
    thunk_FUN_0042ec60(s_denis__bottle__ani1__invalid_num_004db2d8);
  }
  iVar7 = thunk_FUN_00413dd0(&DAT_00565c80,1);
  if (iVar7 != (&DAT_00565d5c)[DAT_00565934]) {
    thunk_FUN_0042ec60(s_denis__cosmos__ani1__invalid_num_004db2a0);
  }
  DAT_00578db4 = thunk_FUN_0049e5c0(s_engine_push_004db290,1);
  DAT_00578db0 = 0;
  DAT_004daae0 = 0xffffffff;
  DAT_00566b78 = thunk_FUN_0049e5c0(s_engine_splash_004db280,1);
  DAT_005669ac = thunk_FUN_0049e5c0(s_engine_brodzeni_004db26c,1);
  DAT_00565d40 = thunk_FUN_0049e5c0(s_engine_impact_004db25c,1);
  DAT_00578d44 = 1;
  thunk_FUN_00460600();
  return;
}


