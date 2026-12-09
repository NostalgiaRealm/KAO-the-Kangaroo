/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0048c4d0 FUN_0048c4d0
 * Signature and identifiers may be inferred. Body: 0048c4d0-0048c79f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048c4d0(int *param_1)

{
  int *piVar1;
  byte *pbVar2;
  float fVar3;
  int iVar4;
  float fVar5;
  undefined4 *puVar6;
  uint uVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  int *piVar11;
  undefined4 uVar12;
  float *pfVar13;
  int iVar14;
  int iVar15;
  int local_24;
  float local_c;
  float local_8;
  float local_4;
  
  piVar11 = param_1;
  thunk_FUN_00474910();
  piVar1 = param_1 + 7;
  if (((DAT_005ab2a4 == 0) && (DAT_005ab2a0 != 0)) && (DAT_005ab2b0 == 0)) {
    uVar12 = thunk_FUN_0049e5c0(s_engine_snowbj_004de1ac,1,0,0,0,0,0);
    thunk_FUN_0049e620(uVar12);
    DAT_005ab2b0 = 0x28;
  }
  if (((200.0 < ABS((double)DAT_005ab2b8)) && (DAT_005ab2c4 == 0)) && (DAT_005ab2a0 == 0)) {
    uVar12 = thunk_FUN_0049e5c0(s_engine_snowbs_004de19c,1,0,0,0,0,0);
    thunk_FUN_0049e620(uVar12);
    DAT_005ab2c4 = 0x50;
  }
  if (((DAT_005ab2a4 != 0) && (DAT_005ab2a0 == 0)) && ((DAT_005ab2b4 == 0 && (DAT_005ab2b0 == 0))))
  {
    uVar12 = thunk_FUN_0049e5c0(s_engine_snowbl_004de17c,1,0,0,0,0,0);
    thunk_FUN_0049e620(uVar12);
    DAT_005ab2b4 = 0x28;
  }
  param_1 = (int *)(_DAT_005ab284 * 0.1);
  if ((float)param_1 < 0.0) {
    param_1 = (int *)0x0;
  }
  if (1.0 < (float)param_1) {
    param_1 = (int *)0x3f800000;
  }
  if ((*piVar11 < piVar11[1]) && (2 < piVar11[0x25])) {
    thunk_FUN_0048c070(*piVar11 * 0x60 + piVar11[5],piVar1);
    piVar11[0x25] = 0;
    *piVar11 = *piVar11 + 1;
  }
  piVar11[0x25] = piVar11[0x25] + 1;
  piVar11[0x22] = piVar11[0x22] + 1;
  local_24 = 1;
  if (1 < *piVar11) {
    iVar15 = 0x60;
    do {
      pfVar13 = (float *)(iVar15 + piVar11[5]);
      *pfVar13 = pfVar13[3] + *pfVar13;
      pfVar13[1] = pfVar13[4] + pfVar13[1];
      pfVar13[2] = pfVar13[5] + pfVar13[2];
      pfVar13[3] = pfVar13[3] + pfVar13[6];
      pfVar13[4] = pfVar13[4] + pfVar13[7];
      pfVar13[5] = pfVar13[5] + pfVar13[8];
      pfVar13[0x12] = (float)((int)pfVar13[0x12] + 1);
      iVar4 = piVar11[5];
      if (*(int *)(iVar15 + 0x4c + iVar4) < *(int *)(iVar15 + 0x48 + iVar4)) {
        thunk_FUN_0048c070(iVar15 + iVar4,piVar11 + 7);
      }
      pfVar13 = (float *)(iVar15 + piVar11[5]);
      fVar8 = DAT_00578d24 + *pfVar13;
      fVar9 = pfVar13[1] + DAT_00578d28;
      fVar10 = pfVar13[2] + DAT_00578d2c;
      fVar3 = (float)((int)pfVar13[0x12] * 3) + pfVar13[0xf];
      if (DAT_005ab2a0 != 0) {
        fVar3 = 0.0;
      }
      if (pfVar13[0xf] == 0.0) {
        fVar3 = 0.0;
      }
      fVar5 = pfVar13[0x15];
      *(float *)((int)fVar5 + 0x1c) = fVar3 * 0.85;
      *(float *)((int)fVar5 + 0x20) = fVar3 * 0.85;
      puVar6 = *(undefined4 **)(iVar15 + 0x54 + piVar11[5]);
      *puVar6 = 0;
      puVar6[1] = 0;
      puVar6[2] = 0;
      iVar14 = *(int *)(iVar15 + 0x48 + piVar11[5]) << 8;
      iVar4 = *(int *)(iVar15 + piVar11[5] + 0x54);
      *(short *)(iVar4 + 0x3c) = (short)iVar14;
      *(float *)(iVar4 + 0xc) = fVar8;
      *(undefined2 *)(iVar4 + 0x38) = 0;
      *(float *)(iVar4 + 0x10) = fVar9;
      *(float *)(iVar4 + 0x14) = fVar10;
      *(undefined2 *)(iVar4 + 0x3a) = 0;
      *(byte *)(iVar4 + 0x3f) = (iVar14 == -0x10000) << 4 | *(byte *)(iVar4 + 0x3f) & 0xef | 0xc;
      uVar7 = *(uint *)(iVar15 + 0x44 + piVar11[5]);
      iVar4 = iVar15 + piVar11[5];
      iVar14 = __ftol();
      iVar15 = iVar15 + 0x60;
      *(uint *)(*(int *)(iVar4 + 0x54) + 0x34) = uVar7 & 0xffffff | iVar14 << 0x18;
      local_24 = local_24 + 1;
    } while (local_24 < *piVar11);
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
    local_8 = local_8 + 32.0;
    thunk_FUN_0049ea50(DAT_004dc850,&local_c,0x44800000,0x44800000,0);
    thunk_FUN_0049f750(DAT_004dc850,(float)param_1 * 0.3 + 0.7,0);
  }
  thunk_FUN_00489c40(*(undefined4 *)(piVar11[5] + 0x54),&DAT_00578d24,3.0 - (float)param_1,0,
                     0x3f4ccccd,DAT_005ab2a0 == 0);
  fVar3 = (float)(piVar11[0x22] * 4 + -0x5a);
  if (0.0 <= fVar3) {
    if (255.0 < fVar3) {
      pbVar2 = (byte *)(*(int *)(piVar11[5] + 0x54) + 0x21);
      *pbVar2 = *pbVar2 | 1;
      return;
    }
    if (16.0 < fVar3) {
      pbVar2 = (byte *)(*(int *)(piVar11[5] + 0x54) + 0x21);
      *pbVar2 = *pbVar2 | 1;
      return;
    }
  }
  return;
}

