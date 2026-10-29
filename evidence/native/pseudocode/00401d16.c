// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401d16

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00466300(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  float *pfVar7;
  float *pfVar8;
  unkbyte10 extraout_ST0;
  float afStack_108 [16];
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined *puStack_c0;
  undefined4 *puStack_bc;
  int iStack_b8;
  undefined *puStack_b4;
  float *pfStack_b0;
  float *pfStack_ac;
  undefined8 uStack_a8;
  undefined *puStack_a0;
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  int iStack_6c;
  float afStack_68 [18];
  undefined4 uStack_20;
  
  if (DAT_00566218 == 0) {
    return;
  }
  if (DAT_00565938 < DAT_00566b80) {
    puStack_a0 = (undefined *)DAT_00578e18;
    uStack_a8 = (double)CONCAT44(0x466330,(undefined4)uStack_a8);
    thunk_FUN_0040f150();
    afStack_68[0] = DAT_00565918;
    puStack_a0 = (undefined *)0x0;
    afStack_68[2] = DAT_00565920;
    afStack_68[1] = DAT_0056591c;
    uStack_20 = 1;
    pfVar7 = afStack_68;
    pfVar8 = afStack_108;
    for (iVar6 = 0x1a; iVar6 != 0; iVar6 = iVar6 + -1) {
      *pfVar8 = *pfVar7;
      pfVar7 = pfVar7 + 1;
      pfVar8 = pfVar8 + 1;
    }
  }
  else {
    puStack_a0 = &DAT_00565a34;
    uStack_a8 = (double)CONCAT44(DAT_00578e18,0x4663a5);
    iVar5 = thunk_FUN_0040f010();
    iVar6 = DAT_00578d14;
    if (iVar5 != 0) {
      fStack_90 = _DAT_00565a34 - _DAT_00566c4c;
      puStack_a0 = (undefined *)-DAT_00578d14;
      fStack_8c = _DAT_00565a38 - _DAT_00566c50;
      uStack_a8 = (double)CONCAT44(&fStack_90,&fStack_90);
      fStack_88 = _DAT_00565a3c - _DAT_00566c54;
      pfStack_ac = (float *)0x466448;
      thunk_FUN_00466840();
      pfStack_ac = (float *)iVar6;
      pfStack_b0 = (float *)&DAT_005660b4;
      _DAT_005660b4 = fStack_90;
      puStack_b4 = &DAT_005660b4;
      _DAT_005660b8 = 0.0;
      _DAT_005660bc = 0.0;
      iStack_b8 = 0x466476;
      thunk_FUN_00466840();
      _DAT_005661ac = fStack_8c;
      iStack_b8 = iVar6;
      puStack_bc = (undefined4 *)&DAT_005661a8;
      _DAT_005661b0 = fStack_88;
      puStack_c0 = &DAT_005661a8;
      _DAT_005661a8 = 0.0;
      uStack_c4 = 0x4664a4;
      thunk_FUN_00466840();
      _DAT_00565904 = ABS(fStack_90);
      _DAT_00565900 = SQRT(fStack_88 * fStack_88 + fStack_8c * fStack_8c);
      fVar3 = _DAT_004c707c;
      fVar1 = _DAT_004c7084;
      if (DAT_00566b80 != 0) {
        iStack_6c = DAT_00566b80 + -1;
        fVar3 = (float)DAT_00566b80;
        fVar1 = (float)iStack_6c;
      }
      fVar1 = fVar1 / (float)DAT_00565938;
      fVar3 = fVar3 / (float)DAT_00565938;
      puStack_a0 = &DAT_005661a8;
      pfStack_ac = &fStack_78;
      fVar2 = (float)_DAT_004c7070 - (_DAT_004c707c - fVar1) * (_DAT_004c707c - fVar1);
      fStack_78 = _DAT_005660b4 * fVar2 + _DAT_00566c4c;
      fStack_74 = _DAT_005660b8 * fVar2 + _DAT_00566c50;
      fStack_70 = _DAT_005660bc * fVar2 + _DAT_00566c54;
      uStack_a8 = (double)(fVar1 * fVar1);
      pfStack_b0 = (float *)0x466572;
      thunk_FUN_00466800();
      pfStack_b0 = &fStack_84;
      puStack_a0 = &DAT_005660b4;
      uStack_a8 = (double)((float)_DAT_004c7070 - (_DAT_004c707c - fVar3) * (_DAT_004c707c - fVar3))
      ;
      pfStack_ac = (float *)&DAT_00566c4c;
      puStack_b4 = (undefined *)0x4665a5;
      thunk_FUN_00428060();
      fVar3 = fVar3 * fVar3;
      fStack_84 = _DAT_005661a8 * fVar3 + fStack_84;
      fStack_80 = _DAT_005661ac * fVar3 + fStack_80;
      fStack_7c = _DAT_005661b0 * fVar3 + fStack_7c;
      fStack_88 = fStack_7c - fStack_70;
      fpatan((float10)fStack_80 - (float10)fStack_74,
             SQRT(((float10)fStack_84 - (float10)fStack_78) *
                  ((float10)fStack_84 - (float10)fStack_78) +
                  (float10)fStack_88 * (float10)fStack_88));
      puStack_b4 = (undefined *)0x466622;
      sVar4 = __ftol();
      fpatan(extraout_ST0,(float10)fStack_88);
      DAT_005668a4 = 0x4000 - sVar4;
      puStack_b4 = (undefined *)0x466647;
      DAT_00565a90 = __ftol();
      puStack_b4 = (undefined *)0x1;
      iStack_b8 = 0x40a00000;
      puStack_bc = &DAT_00565918;
      puStack_c0 = (undefined *)0x1;
      uStack_c4 = 0;
      DAT_00565918 = fStack_78;
      DAT_0056591c = fStack_74;
      DAT_00565920 = fStack_70;
      uStack_c8 = 0x46667f;
      iVar6 = thunk_FUN_00425240();
      if (iVar6 != 0) {
        puStack_a0 = (undefined *)0x0;
        afStack_68[0] = DAT_00565918;
        afStack_68[2] = DAT_00565920;
        afStack_68[1] = DAT_0056591c;
        uStack_20 = 2;
        pfVar7 = afStack_68;
        pfVar8 = afStack_108;
        for (iVar6 = 0x1a; iVar6 != 0; iVar6 = iVar6 + -1) {
          *pfVar8 = *pfVar7;
          pfVar7 = pfVar7 + 1;
          pfVar8 = pfVar8 + 1;
        }
        thunk_FUN_00477190(DAT_00565960);
        DAT_00566218 = 0;
      }
      DAT_00566b80 = DAT_00566b80 + 1;
      return;
    }
    puStack_a0 = (undefined *)0x0;
    afStack_68[0] = DAT_00565918;
    afStack_68[1] = DAT_0056591c;
    afStack_68[2] = DAT_00565920;
    uStack_20 = 2;
    pfVar7 = afStack_68;
    pfVar8 = afStack_108;
    for (iVar6 = 0x1a; iVar6 != 0; iVar6 = iVar6 + -1) {
      *pfVar8 = *pfVar7;
      pfVar7 = pfVar7 + 1;
      pfVar8 = pfVar8 + 1;
    }
  }
  thunk_FUN_00477190(DAT_00565960);
  DAT_00566218 = 0;
  return;
}


