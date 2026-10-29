/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040113b thunk_FUN_00426eb0
 * Signature and identifiers may be inferred. Body: 0040113b-0040113f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00426eb0(void)

{
  float fVar1;
  short sVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  undefined2 extraout_var;
  uint uVar6;
  int iVar7;
  float10 fVar8;
  undefined4 uStack_14;
  uint uStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  iVar7 = 0;
  if (DAT_0055b1b4 == 0) {
    thunk_FUN_004264b0();
    if (DAT_00524864 - _DAT_00524834 <= 0.0) {
      if ((DAT_00524864 - _DAT_00524834 < 0.0) &&
         (_DAT_00524834 = _DAT_00524834 - 4.0, _DAT_00524834 < DAT_00524864)) {
        _DAT_00524834 = DAT_00524864;
      }
    }
    else {
      _DAT_00524834 = _DAT_00524834 + 4.0;
      if (DAT_00524864 < _DAT_00524834) {
        _DAT_00524834 = DAT_00524864;
      }
    }
    FUN_004285d0(DAT_00524830,&DAT_005248f8,0x40800000);
    FUN_004285d0(DAT_0052489c,&DAT_005248fc,0x40800000);
    FUN_00428650(CONCAT22(extraout_var,DAT_005248e0),0x5248de,0x100);
    iVar4 = thunk_FUN_0046d050(&DAT_005248c0,&uStack_14);
    _DAT_00524844 = DAT_005248c0;
    _DAT_00524900 = DAT_005248c0;
    _DAT_0052484c = DAT_005248c8;
    _DAT_00524848 = uStack_14;
    _DAT_00524904 = DAT_005248c4;
    _DAT_00524908 = DAT_005248c8;
    sVar2 = DAT_00578d1c._2_2_;
    if (DAT_0052486c == 0) {
      uStack_10 = 0;
      sVar2 = 0;
    }
    DAT_0052485c = (DAT_005248dc._2_2_ - sVar2) + -0x8000;
    _DAT_00524888 = DAT_005248c0;
    DAT_0052488c = uStack_14;
    _DAT_00524890 = DAT_005248c8;
    if (iVar4 == 0) {
      fVar8 = (float10)DAT_00524910 - (float10)DAT_005248c0;
      DAT_00524838 = 0;
      fStack_4 = (float)((float10)DAT_00524918 - (float10)DAT_005248c8);
      if ((float10)0.0 <
          fVar8 * fVar8 +
          ((float10)DAT_00524914 - (float10)DAT_005248c4) *
          ((float10)DAT_00524914 - (float10)DAT_005248c4) +
          ((float10)DAT_00524918 - (float10)DAT_005248c8) * (float10)fStack_4) {
        fpatan(fVar8,(float10)fStack_4);
        sVar2 = __ftol();
        DAT_0052491c = CONCAT22(DAT_0052491c._2_2_,-0x8000 - sVar2);
      }
    }
    else if (DAT_00524838 == 0) {
      FUN_004b364e();
      if ((((0x14 < DAT_00578d5c) || (DAT_005669e4 == 0)) || (DAT_0052486c == 0)) ||
         (uStack_10 = uStack_10 & 0xffffff00, DAT_00578d60 != 0)) {
        uStack_10 = CONCAT31(uStack_10._1_3_,1);
      }
      FUN_004273e0();
      uVar6 = 0;
      if (DAT_00635758 != 0) {
        do {
          iVar4 = iVar7 + DAT_0063575c;
          if ((((*(uint *)(iVar7 + 0x40 + DAT_0063575c) & 0x100) != 0) &&
              (iVar5 = thunk_FUN_004a6260(&DAT_00578d24,iVar4 + 0x20,iVar4 + 0x2c), iVar5 != 0)) &&
             (DAT_00524914 < *(float *)(iVar4 + 0x30))) {
            DAT_00524914 = *(float *)(iVar4 + 0x30);
          }
          uVar6 = uVar6 + 1;
          iVar7 = iVar7 + 0x4c;
        } while (uVar6 < DAT_00635758);
      }
    }
    else {
      FUN_004b364e(&DAT_00557d94,s_cma_path___16_12f____i_004cf838,(double)DAT_0052490c,
                   *(undefined4 *)(DAT_00524838 + 0x44));
      thunk_FUN_00426aa0();
    }
    if (DAT_004cf684 != 0) {
      uVar3 = __ftol();
      fStack_c = DAT_00524910 - _DAT_00524920;
      DAT_0052492c = CONCAT22(DAT_0052492c._2_2_,uVar3);
      fStack_8 = DAT_00524914 - _DAT_00524924;
      fStack_4 = DAT_00524918 - _DAT_00524928;
      iVar7 = thunk_FUN_0046d610();
      if (iVar7 == 0) {
        fVar1 = 0.04;
      }
      else {
        fVar1 = 0.12;
      }
      _DAT_00524920 = fStack_c * fVar1 + _DAT_00524920;
      _DAT_00524924 = fStack_8 * fVar1 + _DAT_00524924;
      _DAT_00524928 = fStack_4 * fVar1 + _DAT_00524928;
      thunk_FUN_004262b0();
      return;
    }
    _DAT_00524920 = DAT_00524910;
    _DAT_00524924 = DAT_00524914;
    _DAT_00524928 = DAT_00524918;
    DAT_0052492c = CONCAT22(DAT_0052492c._2_2_,(undefined2)DAT_0052491c);
    thunk_FUN_004262b0();
  }
  return;
}

