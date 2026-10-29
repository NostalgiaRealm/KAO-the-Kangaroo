// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048a170

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048a170(int *param_1)

{
  int *piVar1;
  byte *pbVar2;
  float fVar3;
  undefined4 *puVar4;
  float fVar5;
  int *piVar6;
  int iVar7;
  undefined4 uVar8;
  float *pfVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int local_3c;
  float local_34;
  float local_30;
  float local_2c;
  undefined4 local_28;
  float local_24;
  undefined4 local_20;
  undefined1 local_1c [16];
  int local_c;
  
  piVar6 = param_1;
  thunk_FUN_00474910();
  thunk_FUN_0040b1d0(0,s_object_in_fly__d_004de1d0,DAT_005ab2a0);
  if (DAT_00578de0 != 0) {
    local_3c = 1;
    local_34 = *(float *)(DAT_00578de0 + 0x178);
    local_30 = *(float *)(DAT_00578de0 + 0x17c) + _DAT_004c7134;
    local_2c = *(float *)(DAT_00578de0 + 0x180);
    iVar7 = thunk_FUN_00444d60(&local_34,local_1c,1,0);
    if ((iVar7 == 0) || ((*(byte *)(local_c + 0x18) & 1) != 0)) {
      local_3c = 0;
    }
    thunk_FUN_0040b1d0(0,s_RenderMarks__d_004de1bc,local_3c);
  }
  param_1[0x13] = (int)(float)local_3c;
  if (((DAT_005ab2a4 == 0) && (DAT_005ab2a0 != 0)) && (DAT_005ab2b0 == 0)) {
    uVar8 = thunk_FUN_0049e5c0(s_engine_snowbj_004de1ac,1,0,0,0,0,0);
    thunk_FUN_0049e620(uVar8);
    DAT_005ab2b0 = 0x28;
  }
  if (((_DAT_004c71c0 < ABS((double)DAT_005ab2b8)) && (DAT_005ab2c4 == 0)) &&
     ((DAT_005ab2a0 == 0 && (local_3c != 0)))) {
    uVar8 = thunk_FUN_0049e5c0(s_engine_snowbs_004de19c,1,0,0,0,0,0);
    thunk_FUN_0049e620(uVar8);
    DAT_005ab2c4 = 0x50;
  }
  if (((DAT_005ab2a4 != 0) && (DAT_005ab2a0 == 0)) && ((DAT_005ab2b4 == 0 && (DAT_005ab2b0 == 0))))
  {
    uVar8 = thunk_FUN_0049e5c0(s_engine_snowbl_004de17c,1,0,0,0,0,0);
    thunk_FUN_0049e620(uVar8);
    DAT_005ab2b4 = 0x28;
  }
  if (DAT_005ab2a8 == 2) {
    DAT_005ab2a8 = 3;
  }
  piVar1 = param_1 + 7;
  param_1 = (int *)(_DAT_005ab284 * (float)_DAT_004c7470);
  if (_DAT_005ab284 * (float)_DAT_004c7470 < (float)_DAT_004c7280) {
    param_1 = (int *)0x0;
  }
  if ((float)_DAT_004c7070 < (float)param_1) {
    param_1 = (int *)0x3f800000;
  }
  if ((*piVar6 < piVar6[1]) && (2 < piVar6[0x25])) {
    thunk_FUN_00489800(*piVar6 * 0x60 + piVar6[5],piVar1);
    piVar6[0x25] = 0;
    *piVar6 = *piVar6 + 1;
  }
  iVar7 = 1;
  piVar6[0x25] = piVar6[0x25] + 1;
  piVar6[0x22] = piVar6[0x22] + 1;
  if (1 < *piVar6) {
    iVar12 = 0x60;
    do {
      pfVar9 = (float *)(iVar12 + piVar6[5]);
      *pfVar9 = pfVar9[3] + *pfVar9;
      pfVar9[1] = pfVar9[4] + pfVar9[1];
      pfVar9[2] = pfVar9[5] + pfVar9[2];
      pfVar9[3] = pfVar9[3] + pfVar9[6];
      pfVar9[4] = pfVar9[4] + pfVar9[7];
      pfVar9[5] = pfVar9[5] + pfVar9[8];
      pfVar9[0x12] = (float)((int)pfVar9[0x12] + 1);
      iVar10 = piVar6[5] + iVar12;
      if (*(int *)(iVar10 + 0x4c) < *(int *)(iVar10 + 0x48)) {
        thunk_FUN_00489800(iVar10,piVar6 + 7);
      }
      pfVar9 = (float *)(iVar12 + piVar6[5]);
      local_34 = *pfVar9 + (float)piVar6[7];
      local_30 = pfVar9[1] + (float)piVar6[8];
      local_2c = pfVar9[2] + (float)piVar6[9];
      fVar5 = ((float)((int)pfVar9[0x12] * 3) + pfVar9[0xf]) * (float)_DAT_004c77b0;
      if (pfVar9[0xf] == _DAT_004c7084) {
        fVar5 = _DAT_004c7084;
      }
      fVar3 = pfVar9[0x15];
      *(float *)((int)fVar3 + 0x1c) = fVar5;
      *(float *)((int)fVar3 + 0x20) = fVar5;
      puVar4 = *(undefined4 **)(iVar12 + 0x54 + piVar6[5]);
      *puVar4 = 0;
      puVar4[1] = 0;
      puVar4[2] = 0;
      iVar10 = *(int *)(iVar12 + piVar6[5] + 0x54);
      iVar11 = *(int *)(iVar12 + 0x48 + piVar6[5]) << 8;
      *(short *)(iVar10 + 0x3c) = (short)iVar11;
      *(float *)(iVar10 + 0xc) = local_34;
      *(float *)(iVar10 + 0x10) = local_30;
      *(float *)(iVar10 + 0x14) = local_2c;
      *(undefined2 *)(iVar10 + 0x38) = 0;
      *(undefined2 *)(iVar10 + 0x3a) = 0;
      *(byte *)(iVar10 + 0x3f) = (iVar11 == -0x10000) << 4 | *(byte *)(iVar10 + 0x3f) & 0xef | 0xc;
      iVar10 = iVar12 + piVar6[5];
      iVar11 = __ftol();
      iVar12 = iVar12 + 0x60;
      iVar7 = iVar7 + 1;
      *(uint *)(*(int *)(iVar10 + 0x54) + 0x34) =
           iVar11 << 0x18 | *(uint *)(iVar10 + 0x44) & 0xffffff;
    } while (iVar7 < *piVar6);
  }
  if ((DAT_004dc850 != -1) && (DAT_004dc854 != -1)) {
    local_24 = DAT_00578d28 + _DAT_004c70e0;
    local_28 = DAT_00578d24;
    local_20 = DAT_00578d2c;
    thunk_FUN_0049ea50(DAT_004dc854,&local_28,0x44800000,0x44800000,0);
    if (DAT_005ab2a0 != 0) {
      local_28 = 0;
      local_24 = 0.0;
      local_20 = 0;
    }
    thunk_FUN_0049ea50(DAT_004dc850,&local_28,0x44800000,0x44800000,0);
    if (local_3c == 0) {
      thunk_FUN_0049f750(DAT_004dc854,0x3f800000,0);
      iVar7 = DAT_004dc850;
    }
    else {
      thunk_FUN_0049f750(DAT_004dc850,((float)param_1 + (float)_DAT_004c7070) * (float)_DAT_004c7108
                         ,0);
      iVar7 = DAT_004dc854;
    }
    thunk_FUN_0049f750(iVar7,0,0);
    if (DAT_005ab2a0 != 0) {
      thunk_FUN_0049f750(DAT_004dc854,0,0);
      thunk_FUN_0049f750(DAT_004dc850,0,0);
    }
  }
  thunk_FUN_00489c40(*(undefined4 *)(piVar6[5] + 0x54),piVar6 + 7,0x3f19999a,0,0x3f99999a,local_3c);
  fVar5 = (float)(piVar6[0x22] * 4 + -0x5a);
  if (_DAT_004c7084 <= fVar5) {
    if (_DAT_004c73ac < fVar5) {
      pbVar2 = (byte *)(*(int *)(piVar6[5] + 0x54) + 0x21);
      *pbVar2 = *pbVar2 | 1;
      return;
    }
    if (_DAT_004c7134 < fVar5) {
      pbVar2 = (byte *)(*(int *)(piVar6[5] + 0x54) + 0x21);
      *pbVar2 = *pbVar2 | 1;
      return;
    }
  }
  return;
}


