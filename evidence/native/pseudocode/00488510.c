// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00488510

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00488510(float param_1)

{
  byte *pbVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  int iVar8;
  float10 fVar9;
  float local_8;
  float local_4;
  
  iVar4 = (int)param_1;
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
LAB_0048870d:
    if (DAT_005ab2a0 != 0) goto LAB_00488761;
    if (DAT_005ab298 == 0) {
LAB_0048871f:
      if ((DAT_005ab2b4 != 0) || (DAT_0058cccc != 0)) goto LAB_00488795;
      uVar5 = thunk_FUN_0049e5c0(s_engine_skuterk_004de168,1,0,0,0,&DAT_0058cccc,0);
      DAT_0057f1c4 = thunk_FUN_0049e620(uVar5);
      DAT_005ab2b4 = 10;
      goto LAB_00488761;
    }
  }
  else {
    if (((DAT_005ab2a0 == 0) && (DAT_005ab298 != 0)) && (DAT_005ab2b0 == 0)) {
      uVar5 = thunk_FUN_0049e5c0(s_engine_splash_004db280,1,0,0,0,0,0);
      thunk_FUN_0049e620(uVar5);
      DAT_005ab2b0 = 10;
    }
    if (DAT_005ab2a4 == 0) goto LAB_0048870d;
    if (DAT_005ab2a0 == 0) {
      if (DAT_005ab298 == 0) {
        if (DAT_005ab2b0 == 0) {
          uVar5 = thunk_FUN_0049e5c0(s_engine_snowbl_004de17c,1,0,0,0,0,0);
          thunk_FUN_0049e620(uVar5);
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
  puVar6 = *(undefined4 **)((int)param_1 + 0x14);
  *(int *)((int)param_1 + 0x88) = *(int *)((int)param_1 + 0x88) + 1;
  fVar2 = _DAT_005ab284 - _DAT_004c7a64;
  *puVar6 = *(undefined4 *)((int)param_1 + 0x1c);
  fVar2 = fVar2 * _DAT_004c7b28;
  puVar6[1] = *(undefined4 *)((int)param_1 + 0x20);
  fVar3 = (float)_DAT_004c7070;
  puVar6[2] = *(undefined4 *)((int)param_1 + 0x24);
  if (fVar2 < fVar3) {
    fVar2 = _DAT_004c707c;
  }
  fVar2 = fVar2 * (float)_DAT_004c79c8 + (float)_DAT_004c7c80;
  fVar9 = (float10)thunk_FUN_004991f0();
  fVar9 = ((float10)fVar2 * (float10)_DAT_004c7b18 * fVar9 + (float10)fVar2) *
          (float10)_DAT_004c7c20 + (float10)_DAT_004c72b0;
  param_1 = (float)fVar9;
  if ((float10)_DAT_004c776c <= fVar9) {
    if (_DAT_004c73ac < param_1) {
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
    local_8 = param_1 * _DAT_004c7c7c + (float)_DAT_004c7440;
    local_4 = param_1 * (float)_DAT_004c7c70 + (float)_DAT_004c7c60;
    if (DAT_005ab2a0 == 0) {
      if (_DAT_004c7084 < _DAT_005aaf8c) {
        _DAT_005aaf8c = _DAT_005aaf8c - (float)_DAT_004c7470;
      }
      local_8 = local_8 + _DAT_005aaf8c;
      if ((float)_DAT_004c7740 < local_8) {
        local_8 = 3.0;
      }
    }
    else {
      if (_DAT_005aaf8c < (float)_DAT_004c7740) {
        _DAT_005aaf8c = _DAT_005aaf8c + (float)_DAT_004c7290;
      }
      local_8 = local_8 + _DAT_005aaf8c;
      if ((float)_DAT_004c7740 < local_8) {
        local_8 = 3.0;
      }
      local_4 = 0.9;
    }
    thunk_FUN_0049f7f0(DAT_004dc850,local_8,0);
    thunk_FUN_0049f750(DAT_004dc850,local_4 * (float)_DAT_004c77b0,0);
    thunk_FUN_0049ea50(DAT_004dc850,&DAT_00578d24,0x477fff00,0x477fff00,0);
    thunk_FUN_0049f7a0(DAT_004dc850,DAT_005ab288,0);
  }
  uVar5 = __ftol();
  *(undefined4 *)(iVar4 + 0x94) = uVar5;
  if (DAT_004dc884 + 1 <= DAT_005aaf9c) {
    if (1 < DAT_004dc884 + 2) {
      iVar8 = DAT_004dc884 + 1;
      puVar6 = &DAT_0057d9b4;
      puVar7 = &DAT_005ab080;
      do {
        iVar8 = iVar8 + -1;
        puVar6[-3] = *puVar6;
        puVar6[-2] = puVar6[1];
        puVar6[-1] = puVar6[2];
        puVar7[-1] = *puVar7;
        puVar6 = puVar6 + 3;
        puVar7 = puVar7 + 1;
      } while (iVar8 != 0);
    }
    DAT_005aaf9c = DAT_005aaf9c + -1;
  }
  iVar8 = DAT_005aaf9c + 1;
  DAT_005aaf9c = iVar8;
  (&DAT_0057d9a8)[iVar8 * 3] = *(undefined4 *)(iVar4 + 0x1c);
  (&DAT_0057d9ac)[iVar8 * 3] = *(undefined4 *)(iVar4 + 0x20);
  (&DAT_0057d9b0)[iVar8 * 3] = *(undefined4 *)(iVar4 + 0x24);
  if ((DAT_005ab298 == 0) || (DAT_005ab2a0 != 0)) {
    uVar5 = 0;
  }
  else {
    uVar5 = 1;
  }
  fVar2 = (float)_DAT_004c7878;
  (&DAT_005ab07c)[iVar8] = uVar5;
  uVar5 = __ftol(param_1 * fVar2 + (float)_DAT_004c77b0,0x3f800000);
  thunk_FUN_00487d20(*(undefined4 *)(*(int *)(iVar4 + 0x14) + 0x54),&DAT_0057d9a8,
                     (undefined4 *)(iVar4 + 0x1c),0x3fa66666,uVar5);
  pbVar1 = (byte *)(*(int *)(*(int *)(iVar4 + 0x14) + 0x54) + 0x21);
  *pbVar1 = *pbVar1 | 1;
  return;
}


