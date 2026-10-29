// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402ef5

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0042a950(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  float *pfVar1;
  char cVar2;
  undefined4 *puVar3;
  char *pcVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int *piVar9;
  int iVar10;
  int *piVar11;
  char *pcVar12;
  undefined8 uStack_8b0;
  undefined4 uStack_8a8;
  undefined4 uStack_8a4;
  int iStack_8a0;
  undefined4 uStack_89c;
  undefined4 uStack_898;
  undefined4 uStack_894;
  undefined4 uStack_890;
  undefined1 auStack_88c [128];
  char acStack_80c [1024];
  char acStack_40c [1024];
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_004c5196;
  pvStack_c = ExceptionList;
  iVar10 = 0;
  uStack_8a8 = 0;
  uStack_8a4 = 0;
  iStack_8a0 = 0;
  uStack_89c = 0;
  uStack_898 = 0;
  uStack_894 = 0;
  uStack_890 = 0;
  piVar9 = param_1;
  ExceptionList = &pvStack_c;
  for (iVar6 = 0x130; iVar6 != 0; iVar6 = iVar6 + -1) {
    *piVar9 = 0;
    piVar9 = piVar9 + 1;
  }
  uStack_4 = 1;
  thunk_FUN_004737d0(param_3,0,1,1,1);
  param_1[0xba] = param_4;
  piVar9 = param_1;
  do {
    piVar11 = piVar9 + 6;
    FUN_004b364e(auStack_88c,s__c_object__s_004d042c,(6 < iVar10) + '1',
                 (&PTR_DAT_004cfda4)[iVar10 % 7]);
    thunk_FUN_00473140(auStack_88c,acStack_80c);
    pcVar4 = _strchr(acStack_80c,0x2c);
    if (pcVar4 == (char *)0x0) {
      thunk_FUN_0042ec60(s__s___s_anim__parse_error_004d040c,uStack_89c,auStack_88c);
    }
    *pcVar4 = '\0';
    uVar5 = thunk_FUN_0042ef00(acStack_80c);
    uStack_8b0 = (double)CONCAT44(uStack_8b0._4_4_,uVar5);
    iVar6 = thunk_FUN_00413e50(param_4,uVar5);
    *piVar11 = iVar6;
    if (iVar6 < 0) {
      thunk_FUN_0042ec60(s__s__anim___s__not_found__004d03ec,uStack_89c,(int *)uStack_8b0);
    }
    uVar5 = thunk_FUN_0042ef00(pcVar4 + 1);
    iVar6 = FUN_004b31fd(uVar5);
    piVar9[7] = iVar6;
    iVar6 = thunk_FUN_00413dd0(param_4,*piVar11);
    piVar9[8] = iVar6;
    iVar10 = iVar10 + 1;
    piVar9 = piVar11;
  } while (iVar10 < 0xe);
  iVar6 = 0;
  uStack_8b0 = (double)CONCAT44(uStack_8b0._4_4_,param_1 + 0x60);
  do {
    if (iVar6 % 7 != 0) {
      FUN_004b364e(auStack_88c,s__c_denis__s_004d03dc,(6 < iVar6) + '1',
                   (&PTR_DAT_004cfda4)[iVar6 % 7]);
      thunk_FUN_00473140(auStack_88c,acStack_80c);
      pcVar4 = _strchr(acStack_80c,0x2c);
      if (pcVar4 == (char *)0x0) {
        thunk_FUN_0042ec60(s__s___s_anim__parse_error_004d040c,uStack_89c,auStack_88c);
      }
      *pcVar4 = '\0';
      uVar5 = thunk_FUN_0042ef00(acStack_80c);
      iVar10 = thunk_FUN_00413e50(&DAT_005660d0,uVar5);
      *(int *)uStack_8b0 = iVar10;
      if (iVar10 < 0) {
        thunk_FUN_0042ec60(s__s__anim___s__not_found__004d03ec,uStack_89c,uVar5);
      }
      uVar5 = thunk_FUN_0042ef00(pcVar4 + 1);
      uVar5 = FUN_004b31fd(uVar5);
      puVar3 = (int *)uStack_8b0;
      ((int *)uStack_8b0)[1] = uVar5;
      uVar5 = thunk_FUN_00413dd0(&DAT_005660d0,*(int *)uStack_8b0);
      puVar3[2] = uVar5;
    }
    iVar6 = iVar6 + 1;
    uStack_8b0 = (double)CONCAT44(uStack_8b0._4_4_,(int)(int *)uStack_8b0 + 0x18);
  } while (iVar6 < 0xe);
  thunk_FUN_00472da0(s_1_denis_speedup_once_004d03c0,param_1 + 0x81);
  thunk_FUN_00472da0(s_1_denis_slowdown_once_004d03a4,param_1 + 0x87);
  thunk_FUN_00472da0(s_2_denis_speedup_once_004d0388,param_1 + 0xab);
  thunk_FUN_00472da0(s_2_denis_slowdown_once_004d036c,param_1 + 0xb1);
  thunk_FUN_00472da0(s_1_object_speedup_once_004d0350,param_1 + 0x27);
  thunk_FUN_00472da0(s_1_object_slowdown_once_004d0334,param_1 + 0x2d);
  thunk_FUN_00472da0(s_2_object_speedup_once_004d0318,param_1 + 0x51);
  thunk_FUN_00472da0(s_2_object_slowdown_once_004d02fc,param_1 + 0x57);
  thunk_FUN_00472da0(s_collide_mesh_004d02ec,param_1 + 0xf4);
  thunk_FUN_00472c30(s_collide_rad_004d02dc,param_1 + 0xf5);
  thunk_FUN_00472c30(s_EM_minspeed_004d02cc,param_1 + 0xd3);
  thunk_FUN_00472c30(s_EM_maxspeed_004d02bc,param_1 + 0xd4);
  thunk_FUN_00472c30(s_EM_maxstrafe_004d02ac,param_1 + 0xd5);
  thunk_FUN_00472c30(s_EM_gravity_004d029c,param_1 + 0xd6);
  thunk_FUN_00472c30(s_EM_hspeed_004d0290,param_1 + 0xd7);
  thunk_FUN_00472c30(s_EM_vspeed_004d0284,param_1 + 0xd8);
  pfVar1 = (float *)(param_1 + 0xd9);
  thunk_FUN_00472c30(s_EM_acceleration_004d0270,pfVar1);
  uStack_8b0 = (double)*pfVar1;
  if ((*pfVar1 < (float)_DAT_004c75f8) ||
     (uStack_8b0 = (double)*pfVar1, (float)_DAT_004c7108 < *pfVar1)) {
    thunk_FUN_0042ec60(s__s__invalid_EM_acceleration____3_004d0244,param_3,(int *)uStack_8b0,
                       uStack_8b0._4_4_);
  }
  thunk_FUN_00472c30(s_EM_trnx_004d0238,param_1 + 0xda);
  thunk_FUN_00472c30(s_EM_strx_004d022c,param_1 + 0xdb);
  thunk_FUN_00472c30(s_EM_forw_004d0220,param_1 + 0xdc);
  thunk_FUN_00472c30(s_EM_back_004d0214,param_1 + 0xdd);
  thunk_FUN_00472c30(s_NM_minspeed_004d0204,param_1 + 0xde);
  thunk_FUN_00472c30(s_NM_maxspeed_004d01f4,param_1 + 0xdf);
  thunk_FUN_00472c30(s_NM_maxstrafe_004d01e4,param_1 + 0xe0);
  thunk_FUN_00472c30(s_NM_gravity_004d01d4,param_1 + 0xe1);
  thunk_FUN_00472c30(s_NM_hspeed_004d01c8,param_1 + 0xe2);
  thunk_FUN_00472c30(s_NM_vspeed_004d01bc,param_1 + 0xe3);
  pfVar1 = (float *)(param_1 + 0xe4);
  thunk_FUN_00472c30(s_NM_acceleration_004d01a8,pfVar1);
  uStack_8b0 = (double)*pfVar1;
  if ((*pfVar1 < (float)_DAT_004c75f8) ||
     (uStack_8b0 = (double)*pfVar1, (float)_DAT_004c7108 < *pfVar1)) {
    thunk_FUN_0042ec60(s__s__invalid_NM_acceleration____3_004d017c,param_3,(int *)uStack_8b0,
                       uStack_8b0._4_4_);
  }
  thunk_FUN_00472c30(s_NM_trnx_004d0170,param_1 + 0xe5);
  thunk_FUN_00472c30(s_NM_strx_004d0164,param_1 + 0xe6);
  thunk_FUN_00472c30(s_NM_forw_004d0158,param_1 + 0xe7);
  thunk_FUN_00472c30(s_NM_back_004d014c,param_1 + 0xe8);
  thunk_FUN_00472c30(s_HM_minspeed_004d013c,param_1 + 0xe9);
  thunk_FUN_00472c30(s_HM_maxspeed_004d012c,param_1 + 0xea);
  thunk_FUN_00472c30(s_HM_maxstrafe_004d011c,param_1 + 0xeb);
  thunk_FUN_00472c30(s_HM_gravity_004d010c,param_1 + 0xec);
  thunk_FUN_00472c30(s_HM_hspeed_004d0100,param_1 + 0xed);
  thunk_FUN_00472c30(s_HM_vspeed_004d00f4,param_1 + 0xee);
  pfVar1 = (float *)(param_1 + 0xef);
  thunk_FUN_00472c30(s_HM_acceleration_004d00e0,pfVar1);
  uStack_8b0 = (double)*pfVar1;
  if ((*pfVar1 < (float)_DAT_004c75f8) ||
     (uStack_8b0 = (double)*pfVar1, (float)_DAT_004c7108 < *pfVar1)) {
    thunk_FUN_0042ec60(s__s__invalid_HM_acceleration____3_004d00b4,param_3,(int *)uStack_8b0,
                       uStack_8b0._4_4_);
  }
  thunk_FUN_00472c30(s_HM_trnx_004d00a8,param_1 + 0xf0);
  thunk_FUN_00472c30(s_HM_strx_004d009c,param_1 + 0xf1);
  thunk_FUN_00472c30(s_HM_forw_004d0090,param_1 + 0xf2);
  thunk_FUN_00472c30(s_HM_back_004d0084,param_1 + 0xf3);
  pfVar1 = (float *)(param_1 + 0x103);
  uStack_894 = 1;
  thunk_FUN_00472c30(s_banking_004d0078,pfVar1);
  uStack_8b0 = (double)*pfVar1;
  if ((*pfVar1 < (float)_DAT_004c76b0) ||
     (uStack_8b0 = (double)*pfVar1, (float)_DAT_004c7070 < *pfVar1)) {
    thunk_FUN_0042ec60(s__s__invalid_banking____3f___004d0054,param_3,(int *)uStack_8b0,
                       uStack_8b0._4_4_);
  }
  iVar6 = thunk_FUN_00473140(s_particle_class_004d0040,acStack_80c);
  if (iVar6 == 0) {
    param_1[0x11b] = -1;
  }
  else {
    iVar6 = thunk_FUN_00474ea0(acStack_80c);
    param_1[0x11b] = iVar6;
  }
  thunk_FUN_00472ac0(s_particle_param1_004d002c,param_1 + 0x11c);
  thunk_FUN_00472ac0(s_particle_param2_004d0018,param_1 + 0x11d);
  thunk_FUN_00472ac0(s_particle_param3_004d0004,param_1 + 0x11e);
  thunk_FUN_00472ac0(s_particle_param4_004cfff0,param_1 + 0x11f);
  thunk_FUN_00472440(s_particle_color_004cffdc,param_1 + 0x120);
  thunk_FUN_00472fd0(s_particle_min_004cffcc,param_1 + 0x121);
  thunk_FUN_00472fd0(s_particle_max_004cffbc,param_1 + 0x124);
  thunk_FUN_00473140(s_particle_anims_004cffa8,acStack_80c);
  if ((param_1[0x11b] != -1) &&
     (FUN_0042b970(param_1,0,acStack_80c,&uStack_8a8), *(int *)(param_1[0xba] + 0xc) == 0)) {
    thunk_FUN_0042ec60(s__s__no_particle_emiter_in_mesh__004cff80,uStack_89c);
  }
  iVar6 = thunk_FUN_00472c30(s_object_strafe_y_004cff6c,&uStack_8b0);
  if (iVar6 == 0) {
    uStack_8b0 = (double)((ulonglong)uStack_8b0 & 0xffffffff00000000);
  }
  if (((float)(int *)uStack_8b0 < (float)_DAT_004c7280) ||
     ((float)_DAT_004c7258 < (float)(int *)uStack_8b0)) {
    thunk_FUN_0042ec60(s__s__invalid_value_for_key___s___004cff44,uStack_89c,
                       s_object_strafe_y_004cff6c);
  }
  iVar6 = __ftol();
  param_1[0xc4] = iVar6;
  iVar6 = thunk_FUN_00472c30(s_object_strafe_z_004cff30,&uStack_8b0);
  if (iVar6 == 0) {
    uStack_8b0 = (double)CONCAT44(uStack_8b0._4_4_,0x40a00000);
  }
  if (((float)(int *)uStack_8b0 < (float)_DAT_004c7280) ||
     ((float)_DAT_004c7258 < (float)(int *)uStack_8b0)) {
    thunk_FUN_0042ec60(s__s__invalid_value_for_key___s___004cff44,uStack_89c,
                       s_object_strafe_z_004cff30);
  }
  iVar6 = __ftol();
  param_1[0xc5] = iVar6;
  iVar6 = thunk_FUN_00472c30(s_object_rotate_y_004cff1c,&uStack_8b0);
  if (iVar6 == 0) {
    uStack_8b0 = (double)((ulonglong)uStack_8b0 & 0xffffffff00000000);
  }
  if (((float)(int *)uStack_8b0 < (float)_DAT_004c7280) ||
     ((float)_DAT_004c7258 < (float)(int *)uStack_8b0)) {
    thunk_FUN_0042ec60(s__s__invalid_value_for_key___s___004cff44,uStack_89c,
                       s_object_rotate_y_004cff1c);
  }
  iVar6 = __ftol();
  param_1[0xc6] = iVar6;
  iVar6 = thunk_FUN_00472c30(s_object_rotate_z_004cff08,&uStack_8b0);
  if (iVar6 == 0) {
    uStack_8b0 = (double)CONCAT44(uStack_8b0._4_4_,0x41200000);
  }
  if (((float)(int *)uStack_8b0 < (float)_DAT_004c7280) ||
     ((float)_DAT_004c7258 < (float)(int *)uStack_8b0)) {
    thunk_FUN_0042ec60(s__s__invalid_value_for_key___s___004cff44,uStack_89c,
                       s_object_rotate_z_004cff08);
  }
  iVar6 = __ftol();
  pfVar1 = (float *)(param_1 + 0xc3);
  param_1[199] = iVar6;
  *pfVar1 = 5.0;
  thunk_FUN_00472c30(s_jump_height_004cfef8,pfVar1);
  uStack_8b0 = (double)*pfVar1;
  if ((float)_DAT_004c7460 < *pfVar1) {
    thunk_FUN_0042ec60(s__s__jump_height__4_2f_too_large___004cfeb4,param_3,uStack_8b0);
  }
  uVar7 = 0xffffffff;
  pcVar4 = &DAT_00522c90;
  do {
    pcVar12 = pcVar4;
    if (uVar7 == 0) break;
    uVar7 = uVar7 - 1;
    pcVar12 = pcVar4 + 1;
    cVar2 = *pcVar4;
    pcVar4 = pcVar12;
  } while (cVar2 != '\0');
  uVar7 = ~uVar7;
  pcVar4 = pcVar12 + -uVar7;
  pcVar12 = acStack_40c;
  for (uVar8 = uVar7 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
    *(undefined4 *)pcVar12 = *(undefined4 *)pcVar4;
    pcVar4 = pcVar4 + 4;
    pcVar12 = pcVar12 + 4;
  }
  for (uVar7 = uVar7 & 3; uVar7 != 0; uVar7 = uVar7 - 1) {
    *pcVar12 = *pcVar4;
    pcVar4 = pcVar4 + 1;
    pcVar12 = pcVar12 + 1;
  }
  thunk_FUN_00473140(s_fire_anims_004cfea4,acStack_40c);
  FUN_0042b970(param_1,1,acStack_40c,&uStack_8a8);
  iVar6 = 0;
  piVar9 = param_1 + 0xb;
  do {
    if (*piVar9 != 0) {
      thunk_FUN_00473140(s_object_fire_004cfe94,acStack_80c);
      pcVar4 = _strchr(acStack_80c,0x2c);
      if (pcVar4 == (char *)0x0) {
        thunk_FUN_0042ec60(s__s___s_anim__parse_error_004d040c,uStack_89c,s_object_fire_004cfe94);
      }
      *pcVar4 = '\0';
      uVar5 = thunk_FUN_0042ef00(acStack_80c);
      iVar6 = thunk_FUN_00413e50(param_4,uVar5);
      param_1[0x5a] = iVar6;
      if (iVar6 < 0) {
        thunk_FUN_0042ec60(s__s__anim___s__not_found__004d03ec,uStack_89c,uVar5);
      }
      uVar5 = thunk_FUN_0042ef00(pcVar4 + 1);
      iVar6 = FUN_004b31fd(uVar5);
      param_1[0x5b] = iVar6;
      iVar6 = thunk_FUN_00413dd0(param_4,param_1[0x5a]);
      param_1[0x5c] = iVar6;
      thunk_FUN_00473140(s_denis_fire_004cfe84,acStack_80c);
      pcVar4 = _strchr(acStack_80c,0x2c);
      if (pcVar4 == (char *)0x0) {
        thunk_FUN_0042ec60(s__s___s_anim__parse_error_004d040c,uStack_89c,s_denis_fire_004cfe84);
      }
      *pcVar4 = '\0';
      uVar5 = thunk_FUN_0042ef00(acStack_80c);
      iVar6 = thunk_FUN_00413e50(&DAT_005660d0,uVar5);
      param_1[0xb4] = iVar6;
      if (iVar6 < 0) {
        thunk_FUN_0042ec60(s__s__anim___s__not_found__004d03ec,uStack_89c,uVar5);
      }
      uVar5 = thunk_FUN_0042ef00(pcVar4 + 1);
      iVar6 = FUN_004b31fd(uVar5);
      param_1[0xb5] = iVar6;
      iVar6 = thunk_FUN_00413dd0(&DAT_005660d0,param_1[0xb4]);
      param_1[0xb6] = iVar6;
      param_1[0x5d] = 1;
      param_1[0xb7] = 1;
      break;
    }
    iVar6 = iVar6 + 1;
    piVar9 = piVar9 + 6;
  } while (iVar6 < 0xe);
  uStack_894 = 0;
  thunk_FUN_00473c50();
  thunk_FUN_00473bd0();
  thunk_FUN_0042bc90(param_1,param_2);
  iVar6 = *param_1;
  uVar5 = thunk_FUN_0049a380(*(int *)(iVar6 + 0x48) << 5,0x11a,
                             s_C__Tate_Tatuator_denis_asrc_cont_004cfe50);
  *(undefined4 *)(iVar6 + 0x40) = uVar5;
  uStack_4 = 2;
  thunk_FUN_00473bd0();
  uStack_4 = 0xffffffff;
  if (iStack_8a0 != 0) {
    iVar6 = iStack_8a0 + -4;
    FUN_004b3526(iStack_8a0,0x10,*(undefined4 *)(iStack_8a0 + -4),thunk_FUN_0040e270);
    thunk_FUN_0049a740(iVar6,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
  }
  ExceptionList = pvStack_c;
  return;
}


