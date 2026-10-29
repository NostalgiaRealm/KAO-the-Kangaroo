// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00466300

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00466300(void)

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
  undefined8 local_a8;
  undefined *puStack_a0;
  float local_90;
  float local_8c;
  float local_88;
  float local_84;
  float local_80;
  float local_7c;
  float local_78;
  float local_74;
  float local_70;
  int local_6c;
  float local_68 [18];
  undefined4 local_20;
  
  if (DAT_00566218 == 0) {
    return;
  }
  if (DAT_00565938 < DAT_00566b80) {
    puStack_a0 = (undefined *)DAT_00578e18;
    local_a8 = (double)CONCAT44(0x466330,(undefined4)local_a8);
    thunk_FUN_0040f150();
    local_68[0] = DAT_00565918;
    puStack_a0 = (undefined *)0x0;
    local_68[2] = DAT_00565920;
    local_68[1] = DAT_0056591c;
    local_20 = 1;
    pfVar7 = local_68;
    pfVar8 = afStack_108;
    for (iVar6 = 0x1a; iVar6 != 0; iVar6 = iVar6 + -1) {
      *pfVar8 = *pfVar7;
      pfVar7 = pfVar7 + 1;
      pfVar8 = pfVar8 + 1;
    }
  }
  else {
    puStack_a0 = &DAT_00565a34;
    local_a8 = (double)CONCAT44(DAT_00578e18,0x4663a5);
    iVar5 = thunk_FUN_0040f010();
    iVar6 = DAT_00578d14;
    if (iVar5 != 0) {
      local_90 = _DAT_00565a34 - _DAT_00566c4c;
      puStack_a0 = (undefined *)-DAT_00578d14;
      local_8c = _DAT_00565a38 - _DAT_00566c50;
      local_a8 = (double)CONCAT44(&local_90,&local_90);
      local_88 = _DAT_00565a3c - _DAT_00566c54;
      pfStack_ac = (float *)0x466448;
      thunk_FUN_00466840();
      pfStack_ac = (float *)iVar6;
      pfStack_b0 = (float *)&DAT_005660b4;
      _DAT_005660b4 = local_90;
      puStack_b4 = &DAT_005660b4;
      _DAT_005660b8 = 0.0;
      _DAT_005660bc = 0.0;
      iStack_b8 = 0x466476;
      thunk_FUN_00466840();
      _DAT_005661ac = local_8c;
      iStack_b8 = iVar6;
      puStack_bc = (undefined4 *)&DAT_005661a8;
      _DAT_005661b0 = local_88;
      puStack_c0 = &DAT_005661a8;
      _DAT_005661a8 = 0.0;
      uStack_c4 = 0x4664a4;
      thunk_FUN_00466840();
      _DAT_00565904 = ABS(local_90);
      _DAT_00565900 = SQRT(local_88 * local_88 + local_8c * local_8c);
      fVar3 = _DAT_004c707c;
      fVar1 = _DAT_004c7084;
      if (DAT_00566b80 != 0) {
        local_6c = DAT_00566b80 + -1;
        fVar3 = (float)DAT_00566b80;
        fVar1 = (float)local_6c;
      }
      fVar1 = fVar1 / (float)DAT_00565938;
      fVar3 = fVar3 / (float)DAT_00565938;
      puStack_a0 = &DAT_005661a8;
      pfStack_ac = &local_78;
      fVar2 = (float)_DAT_004c7070 - (_DAT_004c707c - fVar1) * (_DAT_004c707c - fVar1);
      local_78 = _DAT_005660b4 * fVar2 + _DAT_00566c4c;
      local_74 = _DAT_005660b8 * fVar2 + _DAT_00566c50;
      local_70 = _DAT_005660bc * fVar2 + _DAT_00566c54;
      local_a8 = (double)(fVar1 * fVar1);
      pfStack_b0 = (float *)0x466572;
      thunk_FUN_00466800();
      pfStack_b0 = &local_84;
      puStack_a0 = &DAT_005660b4;
      local_a8 = (double)((float)_DAT_004c7070 - (_DAT_004c707c - fVar3) * (_DAT_004c707c - fVar3));
      pfStack_ac = (float *)&DAT_00566c4c;
      puStack_b4 = (undefined *)0x4665a5;
      thunk_FUN_00428060();
      fVar3 = fVar3 * fVar3;
      local_84 = _DAT_005661a8 * fVar3 + local_84;
      local_80 = _DAT_005661ac * fVar3 + local_80;
      local_7c = _DAT_005661b0 * fVar3 + local_7c;
      local_88 = local_7c - local_70;
      fpatan((float10)local_80 - (float10)local_74,
             SQRT(((float10)local_84 - (float10)local_78) * ((float10)local_84 - (float10)local_78)
                  + (float10)local_88 * (float10)local_88));
      puStack_b4 = (undefined *)0x466622;
      sVar4 = __ftol();
      fpatan(extraout_ST0,(float10)local_88);
      DAT_005668a4 = 0x4000 - sVar4;
      puStack_b4 = (undefined *)0x466647;
      DAT_00565a90 = __ftol();
      puStack_b4 = (undefined *)0x1;
      iStack_b8 = 0x40a00000;
      puStack_bc = &DAT_00565918;
      puStack_c0 = (undefined *)0x1;
      uStack_c4 = 0;
      DAT_00565918 = local_78;
      DAT_0056591c = local_74;
      DAT_00565920 = local_70;
      uStack_c8 = 0x46667f;
      iVar6 = thunk_FUN_00425240();
      if (iVar6 != 0) {
        puStack_a0 = (undefined *)0x0;
        local_68[0] = DAT_00565918;
        local_68[2] = DAT_00565920;
        local_68[1] = DAT_0056591c;
        local_20 = 2;
        pfVar7 = local_68;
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
    local_68[0] = DAT_00565918;
    local_68[1] = DAT_0056591c;
    local_68[2] = DAT_00565920;
    local_20 = 2;
    pfVar7 = local_68;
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


