// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004027f7

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_00421c00(float *param_1,float *param_2,float *param_3,float *param_4)

{
  float fVar1;
  float fVar2;
  uint uVar3;
  uint uVar4;
  float fStack_8;
  float fStack_4;
  
  uVar3 = 0;
  if (*param_2 < *param_4) {
    uVar3 = 2;
  }
  if (param_4[3] < *param_2) {
    uVar3 = uVar3 | 1;
  }
  if (param_2[1] < param_4[1]) {
    uVar3 = uVar3 | 8;
  }
  if (param_4[4] < param_2[1]) {
    uVar3 = uVar3 | 4;
  }
  if (param_2[2] < param_4[2]) {
    uVar3 = uVar3 | 0x10;
  }
  if (param_4[5] < param_2[2]) {
    uVar3 = uVar3 | 0x20;
  }
  if (uVar3 == 0) {
    *param_1 = *param_2;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    return 1;
  }
  uVar4 = 0;
  if (*param_3 < *param_4) {
    uVar4 = 2;
  }
  if (param_4[3] < *param_3) {
    uVar4 = uVar4 | 1;
  }
  if (param_3[1] < param_4[1]) {
    uVar4 = uVar4 | 8;
  }
  if (param_4[4] < param_3[1]) {
    uVar4 = uVar4 | 4;
  }
  if (param_3[2] < param_4[2]) {
    uVar4 = uVar4 | 0x10;
  }
  if (param_4[5] < param_3[2]) {
    uVar4 = uVar4 | 0x20;
  }
  fVar1 = *param_2;
  fStack_8 = param_2[1];
  fStack_4 = param_2[2];
  while ((uVar3 != 0 || (uVar4 != 0))) {
    if ((uVar3 & uVar4) != 0) {
      return 0;
    }
    if ((uVar3 & 1) == 0) {
      if ((uVar3 & 8) != 0) {
        fVar2 = param_3[1] - fStack_8;
        fStack_8 = param_4[1];
        uVar3 = 0;
        fVar2 = (float)_DAT_004c7070 / fVar2;
        fVar1 = (*param_4 - fVar1) * fVar2 + fVar1;
        fStack_4 = (param_4[5] - fStack_4) * fVar2 + fStack_4;
        if (fVar1 < *param_4) {
          uVar3 = 2;
        }
        if (param_4[3] < fVar1) {
          uVar3 = uVar3 | 1;
        }
        goto LAB_00421d8c;
      }
      if ((uVar3 & 4) != 0) {
        fVar2 = param_3[1] - fStack_8;
        fStack_8 = param_4[4];
        uVar3 = 0;
        fVar2 = (float)_DAT_004c7070 / fVar2;
        fVar1 = (param_4[3] - fVar1) * fVar2 + fVar1;
        fStack_4 = (param_4[5] - fStack_4) * fVar2 + fStack_4;
        if (fVar1 < *param_4) {
          uVar3 = 2;
        }
        if (param_4[3] < fVar1) {
          uVar3 = uVar3 | 1;
        }
        if (fStack_4 < param_4[2]) goto LAB_00421e56;
        goto LAB_00421e59;
      }
      if ((uVar3 & 0x10) == 0) {
        if ((uVar3 & 0x20) == 0) break;
        fVar2 = param_3[2] - fStack_4;
        fStack_4 = param_4[5];
        uVar3 = 0;
        fVar2 = (float)_DAT_004c7070 / fVar2;
        fVar1 = (param_4[3] - fVar1) * fVar2 + fVar1;
        fStack_8 = (param_4[4] - fStack_8) * fVar2 + fStack_8;
        if (fVar1 < *param_4) {
          uVar3 = 2;
        }
        if (param_4[3] < fVar1) {
          uVar3 = uVar3 | 1;
        }
        if (fStack_8 < param_4[1]) goto LAB_00421ed2;
      }
      else {
        fVar2 = param_3[2] - fStack_4;
        fStack_4 = param_4[2];
        uVar3 = 0;
        fVar2 = (float)_DAT_004c7070 / fVar2;
        fVar1 = (*param_4 - fVar1) * fVar2 + fVar1;
        fStack_8 = (param_4[1] - fStack_8) * fVar2 + fStack_8;
        if (fVar1 < *param_4) {
          uVar3 = 2;
        }
        if (param_4[3] < fVar1) {
          uVar3 = uVar3 | 1;
        }
        if (fStack_8 < param_4[1]) {
LAB_00421ed2:
          uVar3 = uVar3 | 8;
        }
      }
      if (param_4[4] < fStack_8) {
        uVar3 = uVar3 | 4;
      }
    }
    else {
      uVar3 = 0;
      fVar2 = (float)_DAT_004c7070 / (*param_3 - fVar1);
      fVar1 = *param_4;
      fStack_8 = (param_4[1] - fStack_8) * fVar2 + fStack_8;
      fStack_4 = (param_4[2] - fStack_4) * fVar2 + fStack_4;
      if (fStack_8 < param_4[1]) {
        uVar3 = 8;
      }
      if (param_4[4] < fStack_8) {
        uVar3 = uVar3 | 4;
      }
LAB_00421d8c:
      if (fStack_4 < param_4[2]) {
LAB_00421e56:
        uVar3 = uVar3 | 0x10;
      }
LAB_00421e59:
      if (param_4[5] < fStack_4) {
        uVar3 = uVar3 | 0x20;
      }
    }
  }
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  return 1;
}


