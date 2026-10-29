/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00488ef0 FUN_00488ef0
 * Signature and identifiers may be inferred. Body: 00488ef0-004893ec
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00488ef0(float param_1)

{
  byte *pbVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int iVar6;
  float10 extraout_ST0;
  float local_c;
  float local_8;
  
  iVar2 = (int)param_1;
  thunk_FUN_00474910();
  if (0x32 < DAT_005ab2b8) {
    if (DAT_005ab288 <= 0.0) {
      DAT_005ab288 = DAT_005ab288 - 0.001;
    }
    if (0.0 < DAT_005ab288) {
      DAT_005ab288 = DAT_005ab288 - 0.0025;
    }
  }
  if (DAT_005ab2b8 < -0x32) {
    if (0.0 <= DAT_005ab288) {
      DAT_005ab288 = DAT_005ab288 + 0.0001;
    }
    if (DAT_005ab288 <= 0.0) {
      DAT_005ab288 = DAT_005ab288 + 0.0025;
    }
  }
  if ((ABS((double)DAT_005ab2b8) < 50.0) && (0.0 < DAT_005ab288)) {
    DAT_005ab288 = DAT_005ab288 - 0.005;
  }
  if ((ABS((double)DAT_005ab2b8) < 50.0) && (DAT_005ab288 < 0.0)) {
    DAT_005ab288 = DAT_005ab288 + 0.005;
  }
  if (0.1 < DAT_005ab288) {
    DAT_005ab288 = 0.1;
  }
  if (DAT_005ab288 < -0.1) {
    DAT_005ab288 = -0.1;
  }
  if (DAT_005ab2a4 == 0) {
LAB_004890ed:
    if (DAT_005ab2a0 != 0) goto LAB_00489141;
    if (DAT_005ab298 == 0) {
LAB_004890ff:
      if ((DAT_005ab2b4 != 0) || (DAT_005a95b8 != 0)) goto LAB_00489175;
      uVar3 = thunk_FUN_0049e5c0(s_engine_skuterk_004de168,1,0,0,0,&DAT_005a95b8,0);
      DAT_0058cbec = thunk_FUN_0049e620(uVar3);
      DAT_005ab2b4 = 10;
      goto LAB_00489141;
    }
  }
  else {
    if (((DAT_005ab2a0 == 0) && (DAT_005ab298 != 0)) && (DAT_005ab2b0 == 0)) {
      uVar3 = thunk_FUN_0049e5c0(s_engine_splash_004db280,1,0,0,0,0,0);
      thunk_FUN_0049e620(uVar3);
      DAT_005ab2b0 = 10;
    }
    if (DAT_005ab2a4 == 0) goto LAB_004890ed;
    if (DAT_005ab2a0 == 0) {
      if (DAT_005ab298 == 0) {
        if (DAT_005ab2b0 == 0) {
          uVar3 = thunk_FUN_0049e5c0(s_engine_snowbl_004de17c,1,0,0,0,0,0);
          thunk_FUN_0049e620(uVar3);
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
  puVar4 = (undefined4 *)((int)param_1 + 0x1c);
  *(int *)((int)param_1 + 0x88) = *(int *)((int)param_1 + 0x88) + 1;
  param_1 = _DAT_005ab284 * 0.125 - 0.4;
  if (param_1 < 0.0) {
    param_1 = 0.0;
  }
  if (1.0 < param_1) {
    param_1 = 1.0;
  }
  puVar5 = *(undefined4 **)(iVar2 + 0x14);
  local_c = param_1 * 255.0 + 32.0;
  *puVar5 = *puVar4;
  puVar5[1] = *(undefined4 *)(iVar2 + 0x20);
  puVar5[2] = *(undefined4 *)(iVar2 + 0x24);
  if (48.0 <= local_c) {
    if (255.0 < local_c) {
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
    thunk_FUN_0049f7f0(DAT_004dc850,(local_c - 48.0) * 0.001953125 + 1.0,0);
    thunk_FUN_0049f750(DAT_004dc850,local_8 * 0.8,0);
    thunk_FUN_0049ea50(DAT_004dc850,&DAT_00578d24,0x44800000,0x44800000,0);
    thunk_FUN_0049f7a0(DAT_004dc850,DAT_005ab288,0);
  }
  uVar3 = __ftol();
  *(undefined4 *)(iVar2 + 0x94) = uVar3;
  if (DAT_004dc884 + 1 <= DAT_005aaf9c) {
    if (1 < DAT_004dc884 + 2) {
      iVar6 = DAT_004dc884 + 1;
      puVar4 = &DAT_0057d9b4;
      puVar5 = &DAT_005ab080;
      do {
        iVar6 = iVar6 + -1;
        puVar4[-3] = *puVar4;
        puVar4[-2] = puVar4[1];
        puVar4[-1] = puVar4[2];
        puVar5[-1] = *puVar5;
        puVar4 = puVar4 + 3;
        puVar5 = puVar5 + 1;
      } while (iVar6 != 0);
    }
    DAT_005aaf9c = DAT_005aaf9c + -1;
  }
  iVar6 = DAT_005aaf9c + 1;
  DAT_005aaf9c = iVar6;
  (&DAT_0057d9a8)[iVar6 * 3] = *(undefined4 *)(iVar2 + 0x1c);
  (&DAT_0057d9ac)[iVar6 * 3] = *(undefined4 *)(iVar2 + 0x20);
  (&DAT_0057d9b0)[iVar6 * 3] = *(undefined4 *)(iVar2 + 0x24);
  if ((DAT_005ab298 == 0) || (DAT_005ab2a0 != 0)) {
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  (&DAT_005ab07c)[iVar6] = uVar3;
  uVar3 = __ftol(1.0 - (1.0 - param_1) * 0.25,param_1 * 0.25 + 0.3);
  thunk_FUN_00487d20(*(undefined4 *)(*(int *)(iVar2 + 0x14) + 0x54),&DAT_0057d9a8,
                     (undefined4 *)(iVar2 + 0x1c),(float)(extraout_ST0 + (float10)1.5),uVar3);
  pbVar1 = (byte *)(*(int *)(*(int *)(iVar2 + 0x14) + 0x54) + 0x21);
  *pbVar1 = *pbVar1 | 1;
  return;
}

