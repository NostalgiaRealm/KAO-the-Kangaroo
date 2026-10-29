// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048c4d0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048c4d0(int *param_1)

{
  int *piVar1;
  byte *pbVar2;
  int iVar3;
  float fVar4;
  undefined4 *puVar5;
  uint uVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  int *piVar12;
  undefined4 uVar13;
  float *pfVar14;
  int iVar15;
  int iVar16;
  int local_24;
  float local_c;
  float local_8;
  float local_4;
  
  piVar12 = param_1;
  thunk_FUN_00474910();
  piVar1 = param_1 + 7;
  if (((DAT_005ab2a4 == 0) && (DAT_005ab2a0 != 0)) && (DAT_005ab2b0 == 0)) {
    uVar13 = thunk_FUN_0049e5c0(s_engine_snowbj_004de1ac,1,0,0,0,0,0);
    thunk_FUN_0049e620(uVar13);
    DAT_005ab2b0 = 0x28;
  }
  if (((_DAT_004c71c0 < ABS((double)DAT_005ab2b8)) && (DAT_005ab2c4 == 0)) && (DAT_005ab2a0 == 0)) {
    uVar13 = thunk_FUN_0049e5c0(s_engine_snowbs_004de19c,1,0,0,0,0,0);
    thunk_FUN_0049e620(uVar13);
    DAT_005ab2c4 = 0x50;
  }
  if (((DAT_005ab2a4 != 0) && (DAT_005ab2a0 == 0)) && ((DAT_005ab2b4 == 0 && (DAT_005ab2b0 == 0))))
  {
    uVar13 = thunk_FUN_0049e5c0(s_engine_snowbl_004de17c,1,0,0,0,0,0);
    thunk_FUN_0049e620(uVar13);
    DAT_005ab2b4 = 0x28;
  }
  param_1 = (int *)(_DAT_005ab284 * (float)_DAT_004c7470);
  if ((float)param_1 < (float)_DAT_004c7280) {
    param_1 = (int *)0x0;
  }
  if ((float)_DAT_004c7070 < (float)param_1) {
    param_1 = (int *)0x3f800000;
  }
  if ((*piVar12 < piVar12[1]) && (2 < piVar12[0x25])) {
    thunk_FUN_0048c070(*piVar12 * 0x60 + piVar12[5],piVar1);
    piVar12[0x25] = 0;
    *piVar12 = *piVar12 + 1;
  }
  piVar12[0x25] = piVar12[0x25] + 1;
  piVar12[0x22] = piVar12[0x22] + 1;
  local_24 = 1;
  if (1 < *piVar12) {
    iVar16 = 0x60;
    do {
      pfVar14 = (float *)(iVar16 + piVar12[5]);
      *pfVar14 = pfVar14[3] + *pfVar14;
      pfVar14[1] = pfVar14[4] + pfVar14[1];
      pfVar14[2] = pfVar14[5] + pfVar14[2];
      pfVar14[3] = pfVar14[3] + pfVar14[6];
      pfVar14[4] = pfVar14[4] + pfVar14[7];
      pfVar14[5] = pfVar14[5] + pfVar14[8];
      pfVar14[0x12] = (float)((int)pfVar14[0x12] + 1);
      iVar3 = piVar12[5];
      if (*(int *)(iVar16 + 0x4c + iVar3) < *(int *)(iVar16 + 0x48 + iVar3)) {
        thunk_FUN_0048c070(iVar16 + iVar3,piVar12 + 7);
      }
      pfVar14 = (float *)(iVar16 + piVar12[5]);
      fVar7 = DAT_00578d24 + *pfVar14;
      fVar8 = pfVar14[1] + DAT_00578d28;
      fVar9 = pfVar14[2] + DAT_00578d2c;
      fVar10 = (float)((int)pfVar14[0x12] * 3) + pfVar14[0xf];
      if (DAT_005ab2a0 != 0) {
        fVar10 = 0.0;
      }
      if (pfVar14[0xf] == _DAT_004c7084) {
        fVar10 = _DAT_004c7084;
      }
      fVar11 = (float)_DAT_004c7cc8;
      fVar4 = pfVar14[0x15];
      *(float *)((int)fVar4 + 0x1c) = fVar10 * fVar11;
      *(float *)((int)fVar4 + 0x20) = fVar10 * fVar11;
      puVar5 = *(undefined4 **)(iVar16 + 0x54 + piVar12[5]);
      *puVar5 = 0;
      puVar5[1] = 0;
      puVar5[2] = 0;
      iVar15 = *(int *)(iVar16 + 0x48 + piVar12[5]) << 8;
      iVar3 = *(int *)(iVar16 + piVar12[5] + 0x54);
      *(short *)(iVar3 + 0x3c) = (short)iVar15;
      *(float *)(iVar3 + 0xc) = fVar7;
      *(undefined2 *)(iVar3 + 0x38) = 0;
      *(float *)(iVar3 + 0x10) = fVar8;
      *(float *)(iVar3 + 0x14) = fVar9;
      *(undefined2 *)(iVar3 + 0x3a) = 0;
      *(byte *)(iVar3 + 0x3f) = (iVar15 == -0x10000) << 4 | *(byte *)(iVar3 + 0x3f) & 0xef | 0xc;
      uVar6 = *(uint *)(iVar16 + 0x44 + piVar12[5]);
      iVar3 = iVar16 + piVar12[5];
      iVar15 = __ftol();
      iVar16 = iVar16 + 0x60;
      *(uint *)(*(int *)(iVar3 + 0x54) + 0x34) = uVar6 & 0xffffff | iVar15 << 0x18;
      local_24 = local_24 + 1;
    } while (local_24 < *piVar12);
  }
  if (DAT_004dc850 != -1) {
    if (DAT_005ab2a0 == 0) {
      local_c = DAT_00578d24;
      local_8 = DAT_00578d28;
      local_4 = DAT_00578d2c;
    }
    else {
      local_c = 0.0;
      local_8 = 0.0;
      local_4 = 0.0;
    }
    local_8 = local_8 + _DAT_004c7118;
    thunk_FUN_0049ea50(DAT_004dc850,&local_c,0x44800000,0x44800000,0);
    thunk_FUN_0049f750(DAT_004dc850,(float)param_1 * (float)_DAT_004c7400 + (float)_DAT_004c7440,0);
  }
  thunk_FUN_00489c40(*(undefined4 *)(piVar12[5] + 0x54),&DAT_00578d24,
                     (float)_DAT_004c7740 - (float)param_1,0,0x3f4ccccd,DAT_005ab2a0 == 0);
  fVar7 = (float)(piVar12[0x22] * 4 + -0x5a);
  if (_DAT_004c7084 <= fVar7) {
    if (_DAT_004c73ac < fVar7) {
      pbVar2 = (byte *)(*(int *)(piVar12[5] + 0x54) + 0x21);
      *pbVar2 = *pbVar2 | 1;
      return;
    }
    if (_DAT_004c7134 < fVar7) {
      pbVar2 = (byte *)(*(int *)(piVar12[5] + 0x54) + 0x21);
      *pbVar2 = *pbVar2 | 1;
      return;
    }
  }
  return;
}


