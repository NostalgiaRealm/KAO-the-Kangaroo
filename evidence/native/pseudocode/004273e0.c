// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004273e0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004273e0(undefined4 param_1,char param_2)

{
  double dVar1;
  double dVar2;
  float fVar3;
  undefined2 uVar4;
  short sVar5;
  uint uVar6;
  int iVar7;
  undefined2 extraout_var;
  undefined4 uVar8;
  uint uVar9;
  uint uVar10;
  undefined4 *puVar11;
  uint uVar12;
  float10 fVar13;
  float10 fVar14;
  char *pcVar15;
  float local_30;
  float local_2c;
  float local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  float local_18;
  float local_14;
  float local_10;
  undefined1 local_c [12];
  
  if ((param_2 == '\0') && (DAT_0052493c == 0)) {
    DAT_005248dc = CONCAT22(DAT_005248dc._2_2_,(undefined2)DAT_0052492c);
  }
  else {
    DAT_005248dc = CONCAT22(DAT_005248dc._2_2_,DAT_0052485c);
    if (DAT_0052493c != 0) {
      DAT_0052493c = DAT_0052493c + -1;
    }
  }
  DAT_0052481c = _DAT_005248fc + _DAT_004c7688;
  DAT_005248ac = DAT_0052488c;
  thunk_FUN_00426e90(s_Target____2f____2f____2f_004cf9e4,(double)DAT_005248c0,(double)DAT_005248c4,
                     (double)DAT_005248c8);
  thunk_FUN_00426e90(s_Optimal____2f____2f__0x_04X_004cf9c0,(double)DAT_005248ac,
                     (double)DAT_0052481c,DAT_005248dc & 0xffff);
  thunk_FUN_00426e90(s_Current____2f____2f__0x_04X_004cf99c,(double)DAT_005248cc,
                     (double)DAT_00524898,DAT_005248f4 & 0xffff);
  uVar12 = (-(uint)(DAT_00524808 < 4) & 0x11) + 4;
  thunk_FUN_00426e90(s___04i__FailTimer__4i__num_moves_c_004cf968,DAT_00557d3c,DAT_00524808,uVar12);
  uVar9 = 1;
  do {
    uVar10 = 0;
    if (uVar12 != 0) {
      puVar11 = &DAT_004cf694;
      do {
        uVar4 = FUN_00428530(DAT_005248f4 & 0xffff,DAT_005248dc & 0xffff,1,0x100,puVar11[-1]);
        _DAT_005248ec = CONCAT22(DAT_005248ec_2,uVar4);
        _param_2 = DAT_005248cc;
        if (puVar11[1] != 0) {
          fVar3 = DAT_005248ac - DAT_005248cc;
          if ((int)puVar11[1] < 1) {
            if (_DAT_004c7084 <= fVar3) {
LAB_00427598:
              _param_2 = DAT_005248cc - _DAT_004c7684;
            }
            else {
              _param_2 = DAT_005248cc + _DAT_004c7684;
            }
          }
          else if ((float)_DAT_004c7460 <= ABS(fVar3)) {
            if (fVar3 < _DAT_004c7084) goto LAB_00427598;
            _param_2 = DAT_005248cc + _DAT_004c7684;
          }
          else {
            _param_2 = DAT_005248ac;
          }
        }
        fVar13 = (float10)FUN_00428490(DAT_00524898,DAT_0052481c,1,0x40a00000,*puVar11);
        DAT_00524868 = (float)fVar13;
        uVar6 = (_DAT_005248ec & 0xffff) >> 3;
        DAT_005248d4 = _param_2;
        DAT_005248d0 = (float)(&DAT_00628c7c)[uVar6] * DAT_00524868 + _DAT_00524888;
        DAT_005248d8 = _DAT_00524890 - (float)(&DAT_0062ac7c)[uVar6] * DAT_00524868;
        iVar7 = FUN_004280b0(&DAT_005248d0,&DAT_005248c0,DAT_00524868);
        if (iVar7 != 0) {
          if (uVar10 < uVar12) {
            if (uVar9 < 2) {
              thunk_FUN_00426e90(s_Safe_Position_found_after__i_tri_004cf93c,uVar10);
              local_30 = DAT_005248d0 - DAT_005248c0;
              DAT_005248cc = DAT_005248d4;
              DAT_00524898 = DAT_00524868;
              local_2c = DAT_005248d4 - DAT_005248c4;
              DAT_005248f4 = CONCAT22(DAT_005248f4._2_2_,DAT_005248ec);
              DAT_0052491c._0_2_ = DAT_005248ec;
              DAT_00524910 = DAT_005248d0;
              local_28 = DAT_005248d8 - DAT_005248c8;
              DAT_00524914 = DAT_005248d4;
              DAT_00524918 = DAT_005248d8;
              fVar13 = (float10)thunk_FUN_00427fe0(&local_30);
              if ((float10)_DAT_004c7280 < fVar13) {
                fpatan((float10)local_30,(float10)local_28);
                sVar5 = __ftol();
                DAT_0052491c._0_2_ = -0x8000 - sVar5;
              }
              DAT_00524808 = 0;
              return;
            }
            goto LAB_0042764c;
          }
          break;
        }
        uVar10 = uVar10 + 1;
        puVar11 = puVar11 + 3;
      } while (uVar10 < uVar12);
    }
    uVar9 = uVar9 + 1;
  } while (uVar9 < 2);
LAB_0042764c:
  fVar13 = (float10)DAT_00524910 - (float10)DAT_005248c0;
  DAT_0052491c._0_2_ = (short)DAT_005248dc;
  DAT_00524914 = DAT_005248ac;
  local_10 = (float)((float10)DAT_00524918 - (float10)DAT_005248c8);
  if ((float10)_DAT_004c7280 <
      fVar13 * fVar13 +
      ((float10)DAT_005248ac - (float10)DAT_005248c4) *
      ((float10)DAT_005248ac - (float10)DAT_005248c4) +
      ((float10)DAT_00524918 - (float10)DAT_005248c8) * (float10)local_10) {
    fpatan(fVar13,(float10)local_10);
    sVar5 = __ftol();
    DAT_0052491c._0_2_ = -0x8000 - sVar5;
  }
  if (DAT_00524808 < 4) {
    uVar9 = 2;
  }
  else {
    uVar9 = (DAT_00524808 - 4) % 3;
  }
  if (uVar9 == 0) {
    thunk_FUN_00426e90(s_OptimalSettings_004cf894);
    DAT_00524868 = DAT_0052481c;
    uVar9 = DAT_005248dc & 0xffff;
    _DAT_005248ec = CONCAT22(DAT_005248ec_2,(short)DAT_005248dc);
    DAT_005248d4 = DAT_005248ac;
    DAT_005248d0 = (float)(&DAT_00628c7c)[uVar9 >> 3] * DAT_0052481c + _DAT_00524888;
    DAT_005248d8 = _DAT_00524890 - (float)(&DAT_0062ac7c)[uVar9 >> 3] * DAT_0052481c;
    dVar1 = (double)DAT_0052481c;
    dVar2 = (double)DAT_005248ac;
    pcVar15 = s_Optimal____2f____2f__0x_04X_004cf9c0;
  }
  else if (uVar9 == 1) {
    thunk_FUN_00426e90(s_UpHeadSettings_004cf8cc);
    uVar9 = DAT_005248dc & 0xffff;
    dVar1 = 20.0;
    _DAT_005248ec = CONCAT22(DAT_005248ec_2,(short)DAT_005248dc);
    DAT_00524868 = 20.0;
    DAT_005248d0 = (float)(&DAT_00628c7c)[uVar9 >> 3] * _DAT_004c71dc + _DAT_00524888;
    DAT_005248d4 = DAT_005248ac + (float)_DAT_004c7678;
    DAT_005248d8 = _DAT_00524890 - (float)(&DAT_0062ac7c)[uVar9 >> 3] * _DAT_004c71dc;
    dVar2 = (double)DAT_005248d4;
    pcVar15 = s_UpHead____2f____2f__0x_04X_004cf8a8;
  }
  else {
    if (uVar9 != 2) goto LAB_00427b84;
    uVar9 = (DAT_005248f4 & 0xffff) >> 3;
    _DAT_00524870 = DAT_005248c0;
    _DAT_00524878 = DAT_005248c8;
    _DAT_0052487c = (float)(&DAT_00628c7c)[uVar9] * DAT_00524868 + _DAT_00524888;
    local_2c = DAT_005248cc;
    _DAT_00524874 = DAT_005248c4;
    _DAT_00524884 = _DAT_00524890 - (float)(&DAT_0062ac7c)[uVar9] * DAT_00524868;
    _DAT_00524880 = DAT_005248cc;
    local_30 = _DAT_0052487c;
    local_28 = _DAT_00524884;
    iVar7 = thunk_FUN_00422060(&DAT_005248b0,&local_24,&DAT_005248c0,&local_30,3);
    if (iVar7 == 0) {
      _DAT_00524814 = local_20;
      DAT_0052480c = 0;
      _DAT_00524810 = local_24;
      _DAT_00524818 = local_1c;
      fVar13 = (float10)thunk_FUN_00417b20(&DAT_005248c0,&DAT_005248b0);
      if (ABS(fVar13) <= (float10)_DAT_004c7020) goto LAB_0042799c;
      thunk_FUN_00428020(local_c,&DAT_005248c0,&local_24);
      fVar14 = (float10)thunk_FUN_0040b190(local_c);
      thunk_FUN_00428060(&local_18,&local_24,
                         (double)((((float)fVar14 * _DAT_004c7688) / (float)ABS(fVar13)) /
                                 (float)fVar14),local_c);
      DAT_005248d0 = local_18;
      DAT_005248d4 = local_14;
      DAT_005248d8 = local_10;
      thunk_FUN_00426e90(s_FindIntersectionPoint__Intersect_004cf908,(double)local_14);
    }
    else {
      DAT_0052480c = 1;
      _DAT_00524810 = 0;
      _DAT_00524814 = 0;
      _DAT_00524818 = 0;
LAB_0042799c:
      DAT_005248d0 = local_30;
      DAT_005248d4 = local_2c;
      DAT_005248d8 = local_28;
    }
    fVar3 = SQRT((DAT_005248d0 - DAT_005248c0) * (DAT_005248d0 - DAT_005248c0) +
                 (DAT_005248d8 - DAT_005248c8) * (DAT_005248d8 - DAT_005248c8));
    if (DAT_00524868 <= fVar3) {
      DAT_005248d0 = local_30;
      DAT_005248d4 = local_2c;
      DAT_005248d8 = local_28;
      fVar3 = DAT_00524868;
    }
    DAT_00524868 = fVar3;
    uVar9 = DAT_005248f4 & 0xffff;
    _DAT_005248ec = CONCAT22(DAT_005248ec_2,(undefined2)DAT_005248f4);
    dVar1 = (double)DAT_00524868;
    dVar2 = (double)DAT_005248d4;
    pcVar15 = s_Intersection____2f____2f__0x_04X_004cf8e0;
  }
  thunk_FUN_00426e90(pcVar15,dVar2,dVar1,uVar9);
LAB_00427b84:
  iVar7 = FUN_004280b0(&DAT_005248d0,&DAT_005248c0,DAT_00524868);
  if (iVar7 != 0) {
    thunk_FUN_00426e90(s_chkpos_success_004cf880);
    DAT_005248cc = DAT_005248d4;
    DAT_00524898 = DAT_00524868;
    DAT_005248f4 = CONCAT22(DAT_005248f4._2_2_,DAT_005248ec);
    uVar4 = FUN_00428530(CONCAT22(extraout_var,DAT_005248ec),DAT_005248dc & 0xffff,1,0x100,
                         DAT_004cf69c);
    _DAT_005248ec = CONCAT22(DAT_005248ec_2,uVar4);
    fVar13 = (float10)FUN_00428490(DAT_005248cc,DAT_005248ac,1,0x41200000,DAT_004cf6a4);
    fVar14 = (float10)FUN_00428490(DAT_00524898,DAT_0052481c,1,0x40a00000,DAT_004cf6a0);
    DAT_00524868 = (float)fVar14;
    uVar9 = (_DAT_005248ec & 0xffff) >> 3;
    DAT_005248d0 = (float)(&DAT_00628c7c)[uVar9] * DAT_00524868 + _DAT_00524888;
    DAT_005248d8 = _DAT_00524890 - (float)(&DAT_0062ac7c)[uVar9] * DAT_00524868;
    DAT_005248d4 = (float)fVar13;
    thunk_FUN_00426e90(s_Find__success__i___2f____2f__0x__004cf854,0xffffffff,(double)(float)fVar13,
                       (double)DAT_00524868,_DAT_005248ec & 0xffff);
    uVar8 = FUN_004280b0(&DAT_005248d0,&DAT_005248c0,DAT_00524868);
    thunk_FUN_00426e90(s_Find__success__i___2f____2f__0x__004cf854,uVar8,(double)DAT_005248d4,
                       (double)DAT_00524868,_DAT_005248ec & 0xffff);
    local_18 = DAT_00524910 - DAT_005248c0;
    DAT_00524808 = 0;
    local_14 = DAT_00524914 - DAT_005248c4;
    local_10 = DAT_00524918 - DAT_005248c8;
    thunk_FUN_00425fe0(&DAT_0052491c,&local_18);
    return;
  }
  DAT_00524808 = DAT_00524808 + 1;
  return;
}


