// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00488ef0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00488ef0(float param_1)

{
  byte *pbVar1;
  bool bVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int iVar9;
  float10 extraout_ST0;
  float local_c;
  float local_8;
  
  iVar5 = (int)param_1;
  thunk_FUN_00474910();
  if (0x32 < DAT_005ab2b8) {
    if (DAT_005ab288 <= (float)_DAT_004c7280) {
      DAT_005ab288 = DAT_005ab288 - (float)_DAT_004c7020;
    }
    if ((float)_DAT_004c7280 < DAT_005ab288) {
      DAT_005ab288 = DAT_005ab288 - (float)_DAT_004c7878;
    }
  }
  if (DAT_005ab2b8 < -0x32) {
    if (_DAT_004c7084 <= DAT_005ab288) {
      DAT_005ab288 = DAT_005ab288 + (float)_DAT_004c7650;
    }
    if (DAT_005ab288 <= _DAT_004c7084) {
      DAT_005ab288 = DAT_005ab288 + (float)_DAT_004c7878;
    }
  }
  if ((ABS((double)DAT_005ab2b8) < _DAT_004c7190) && (_DAT_004c7084 < DAT_005ab288)) {
    DAT_005ab288 = DAT_005ab288 - (float)_DAT_004c72e0;
  }
  if ((ABS((double)DAT_005ab2b8) < _DAT_004c7190) && (DAT_005ab288 < _DAT_004c7084)) {
    DAT_005ab288 = DAT_005ab288 + (float)_DAT_004c72e0;
  }
  if ((float)_DAT_004c7470 < DAT_005ab288) {
    DAT_005ab288 = 0.1;
  }
  if (DAT_005ab288 < (float)_DAT_004c7c90) {
    DAT_005ab288 = -0.1;
  }
  if (DAT_005ab2a4 == 0) {
LAB_004890ed:
    if (DAT_005ab2a0 != 0) goto LAB_00489141;
    if (DAT_005ab298 == 0) {
LAB_004890ff:
      if ((DAT_005ab2b4 != 0) || (DAT_005a95b8 != 0)) goto LAB_00489175;
      uVar6 = thunk_FUN_0049e5c0(s_engine_skuterk_004de168,1,0,0,0,&DAT_005a95b8,0);
      DAT_0058cbec = thunk_FUN_0049e620(uVar6);
      DAT_005ab2b4 = 10;
      goto LAB_00489141;
    }
  }
  else {
    if (((DAT_005ab2a0 == 0) && (DAT_005ab298 != 0)) && (DAT_005ab2b0 == 0)) {
      uVar6 = thunk_FUN_0049e5c0(s_engine_splash_004db280,1,0,0,0,0,0);
      thunk_FUN_0049e620(uVar6);
      DAT_005ab2b0 = 10;
    }
    if (DAT_005ab2a4 == 0) goto LAB_004890ed;
    if (DAT_005ab2a0 == 0) {
      if (DAT_005ab298 == 0) {
        if (DAT_005ab2b0 == 0) {
          uVar6 = thunk_FUN_0049e5c0(s_engine_snowbl_004de17c,1,0,0,0,0,0);
          thunk_FUN_0049e620(uVar6);
          DAT_005ab2b0 = 10;
          goto LAB_004890ed;
        }
        goto LAB_004890ff;
      }
      goto LAB_00489153;
    }
LAB_00489141:
    if ((DAT_005ab298 == 0) && (DAT_005ab2a0 == 0)) goto LAB_00489175;
  }
LAB_00489153:
  if ((DAT_005a95b8 != 0) && (DAT_005ab29c == 0)) {
    thunk_FUN_0049e950(DAT_0058cbec,0);
  }
LAB_00489175:
  puVar7 = (undefined4 *)((int)param_1 + 0x1c);
  *(int *)((int)param_1 + 0x88) = *(int *)((int)param_1 + 0x88) + 1;
  param_1 = _DAT_005ab284 * (float)_DAT_004c79c8 - (float)_DAT_004c73b8;
  if (param_1 < (float)_DAT_004c7280) {
    param_1 = 0.0;
  }
  if ((float)_DAT_004c7070 < param_1) {
    param_1 = 1.0;
  }
  puVar8 = *(undefined4 **)(iVar5 + 0x14);
  local_c = param_1 * (float)_DAT_004c74a0 + (float)_DAT_004c72b0;
  *puVar8 = *puVar7;
  puVar8[1] = *(undefined4 *)(iVar5 + 0x20);
  bVar2 = _DAT_004c776c <= local_c;
  puVar8[2] = *(undefined4 *)(iVar5 + 0x24);
  if (bVar2) {
    if (_DAT_004c73ac < local_c) {
      local_c = 255.0;
    }
  }
  else {
    local_c = 48.0;
  }
  if (DAT_004dc850 != -1) {
    local_8 = 1.0;
    if (DAT_005ab2a0 != 0) {
      local_8 = 0.0;
    }
    thunk_FUN_0049f7f0(DAT_004dc850,
                       (local_c - (float)_DAT_004c7128) * (float)_DAT_004c79f8 +
                       (float)_DAT_004c7070,0);
    thunk_FUN_0049f750(DAT_004dc850,local_8 * (float)_DAT_004c77b0,0);
    thunk_FUN_0049ea50(DAT_004dc850,&DAT_00578d24,0x44800000,0x44800000,0);
    thunk_FUN_0049f7a0(DAT_004dc850,DAT_005ab288,0);
  }
  uVar6 = __ftol();
  *(undefined4 *)(iVar5 + 0x94) = uVar6;
  if (DAT_004dc884 + 1 <= DAT_005aaf9c) {
    if (1 < DAT_004dc884 + 2) {
      iVar9 = DAT_004dc884 + 1;
      puVar7 = &DAT_0057d9b4;
      puVar8 = &DAT_005ab080;
      do {
        iVar9 = iVar9 + -1;
        puVar7[-3] = *puVar7;
        puVar7[-2] = puVar7[1];
        puVar7[-1] = puVar7[2];
        puVar8[-1] = *puVar8;
        puVar7 = puVar7 + 3;
        puVar8 = puVar8 + 1;
      } while (iVar9 != 0);
    }
    DAT_005aaf9c = DAT_005aaf9c + -1;
  }
  iVar9 = DAT_005aaf9c + 1;
  DAT_005aaf9c = iVar9;
  (&DAT_0057d9a8)[iVar9 * 3] = *(undefined4 *)(iVar5 + 0x1c);
  (&DAT_0057d9ac)[iVar9 * 3] = *(undefined4 *)(iVar5 + 0x20);
  (&DAT_0057d9b0)[iVar9 * 3] = *(undefined4 *)(iVar5 + 0x24);
  if ((DAT_005ab298 == 0) || (DAT_005ab2a0 != 0)) {
    uVar6 = 0;
  }
  else {
    uVar6 = 1;
  }
  fVar3 = (float)_DAT_004c7070;
  fVar4 = (float)_DAT_004c7140;
  (&DAT_005ab07c)[iVar9] = uVar6;
  uVar6 = __ftol((float)_DAT_004c7070 - (fVar3 - param_1) * (float)_DAT_004c7140,
                 param_1 * fVar4 + (float)_DAT_004c7400);
  thunk_FUN_00487d20(*(undefined4 *)(*(int *)(iVar5 + 0x14) + 0x54),&DAT_0057d9a8,
                     (undefined4 *)(iVar5 + 0x1c),(float)(extraout_ST0 + (float10)_DAT_004c7350),
                     uVar6);
  pbVar1 = (byte *)(*(int *)(*(int *)(iVar5 + 0x14) + 0x54) + 0x21);
  *pbVar1 = *pbVar1 | 1;
  return;
}


