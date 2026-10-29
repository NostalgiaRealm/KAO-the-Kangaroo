/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00488510 FUN_00488510
 * Signature and identifiers may be inferred. Body: 00488510-00488abb
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00488510(float param_1)

{
  byte *pbVar1;
  float fVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  float10 fVar8;
  float local_8;
  float local_4;
  
  iVar3 = (int)param_1;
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
LAB_0048870d:
    if (DAT_005ab2a0 != 0) goto LAB_00488761;
    if (DAT_005ab298 == 0) {
LAB_0048871f:
      if ((DAT_005ab2b4 != 0) || (DAT_0058cccc != 0)) goto LAB_00488795;
      uVar4 = thunk_FUN_0049e5c0(s_engine_skuterk_004de168,1,0,0,0,&DAT_0058cccc,0);
      DAT_0057f1c4 = thunk_FUN_0049e620(uVar4);
      DAT_005ab2b4 = 10;
      goto LAB_00488761;
    }
  }
  else {
    if (((DAT_005ab2a0 == 0) && (DAT_005ab298 != 0)) && (DAT_005ab2b0 == 0)) {
      uVar4 = thunk_FUN_0049e5c0(s_engine_splash_004db280,1,0,0,0,0,0);
      thunk_FUN_0049e620(uVar4);
      DAT_005ab2b0 = 10;
    }
    if (DAT_005ab2a4 == 0) goto LAB_0048870d;
    if (DAT_005ab2a0 == 0) {
      if (DAT_005ab298 == 0) {
        if (DAT_005ab2b0 == 0) {
          uVar4 = thunk_FUN_0049e5c0(s_engine_snowbl_004de17c,1,0,0,0,0,0);
          thunk_FUN_0049e620(uVar4);
          DAT_005ab2b0 = 10;
          goto LAB_0048870d;
        }
        goto LAB_0048871f;
      }
      goto LAB_00488773;
    }
LAB_00488761:
    if ((DAT_005ab298 == 0) && (DAT_005ab2a0 == 0)) goto LAB_00488795;
  }
LAB_00488773:
  if ((DAT_0058cccc != 0) && (DAT_005ab29c == 0)) {
    thunk_FUN_0049e950(DAT_0057f1c4,0);
  }
LAB_00488795:
  puVar5 = *(undefined4 **)((int)param_1 + 0x14);
  *(int *)((int)param_1 + 0x88) = *(int *)((int)param_1 + 0x88) + 1;
  fVar2 = _DAT_005ab284 - 6.0;
  *puVar5 = *(undefined4 *)((int)param_1 + 0x1c);
  fVar2 = fVar2 * 40.0;
  puVar5[1] = *(undefined4 *)((int)param_1 + 0x20);
  puVar5[2] = *(undefined4 *)((int)param_1 + 0x24);
  if (fVar2 < 1.0) {
    fVar2 = 1.0;
  }
  fVar2 = fVar2 * 0.125 + 35.0;
  fVar8 = (float10)thunk_FUN_004991f0();
  fVar8 = ((float10)fVar2 * (float10)0.0625 * fVar8 + (float10)fVar2) * (float10)1.7000000000000002
          + (float10)32.0;
  param_1 = (float)fVar8;
  if ((float10)48.0 <= fVar8) {
    if (255.0 < param_1) {
      param_1 = 255.0;
    }
  }
  else {
    param_1 = 48.0;
  }
  if (DAT_004dc854 != -1) {
    thunk_FUN_0049ea50(DAT_004dc854,&DAT_00578d24,0x477fff00,0x477fff00,0);
    thunk_FUN_0049f750(DAT_004dc854,0x3f000000,0);
  }
  if (DAT_004dc850 != -1) {
    local_8 = param_1 * 0.01 + 0.7;
    local_4 = param_1 * 0.0009765625 + 0.75;
    if (DAT_005ab2a0 == 0) {
      if (0.0 < _DAT_005aaf8c) {
        _DAT_005aaf8c = _DAT_005aaf8c - 0.1;
      }
      local_8 = local_8 + _DAT_005aaf8c;
      if (3.0 < local_8) {
        local_8 = 3.0;
      }
    }
    else {
      if (_DAT_005aaf8c < 3.0) {
        _DAT_005aaf8c = _DAT_005aaf8c + 0.05;
      }
      local_8 = local_8 + _DAT_005aaf8c;
      if (3.0 < local_8) {
        local_8 = 3.0;
      }
      local_4 = 0.9;
    }
    thunk_FUN_0049f7f0(DAT_004dc850,local_8,0);
    thunk_FUN_0049f750(DAT_004dc850,local_4 * 0.8,0);
    thunk_FUN_0049ea50(DAT_004dc850,&DAT_00578d24,0x477fff00,0x477fff00,0);
    thunk_FUN_0049f7a0(DAT_004dc850,DAT_005ab288,0);
  }
  uVar4 = __ftol();
  *(undefined4 *)(iVar3 + 0x94) = uVar4;
  if (DAT_004dc884 + 1 <= DAT_005aaf9c) {
    if (1 < DAT_004dc884 + 2) {
      iVar7 = DAT_004dc884 + 1;
      puVar5 = &DAT_0057d9b4;
      puVar6 = &DAT_005ab080;
      do {
        iVar7 = iVar7 + -1;
        puVar5[-3] = *puVar5;
        puVar5[-2] = puVar5[1];
        puVar5[-1] = puVar5[2];
        puVar6[-1] = *puVar6;
        puVar5 = puVar5 + 3;
        puVar6 = puVar6 + 1;
      } while (iVar7 != 0);
    }
    DAT_005aaf9c = DAT_005aaf9c + -1;
  }
  iVar7 = DAT_005aaf9c + 1;
  DAT_005aaf9c = iVar7;
  (&DAT_0057d9a8)[iVar7 * 3] = *(undefined4 *)(iVar3 + 0x1c);
  (&DAT_0057d9ac)[iVar7 * 3] = *(undefined4 *)(iVar3 + 0x20);
  (&DAT_0057d9b0)[iVar7 * 3] = *(undefined4 *)(iVar3 + 0x24);
  if ((DAT_005ab298 == 0) || (DAT_005ab2a0 != 0)) {
    uVar4 = 0;
  }
  else {
    uVar4 = 1;
  }
  (&DAT_005ab07c)[iVar7] = uVar4;
  uVar4 = __ftol(param_1 * 0.0025 + 0.8,0x3f800000);
  thunk_FUN_00487d20(*(undefined4 *)(*(int *)(iVar3 + 0x14) + 0x54),&DAT_0057d9a8,
                     (undefined4 *)(iVar3 + 0x1c),0x3fa66666,uVar4);
  pbVar1 = (byte *)(*(int *)(*(int *)(iVar3 + 0x14) + 0x54) + 0x21);
  *pbVar1 = *pbVar1 | 1;
  return;
}

