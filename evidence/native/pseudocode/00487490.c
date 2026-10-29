// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00487490

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00487490(float param_1)

{
  byte *pbVar1;
  int *piVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  float fVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  float10 fVar9;
  float10 fVar10;
  float10 fVar11;
  float fVar12;
  
  iVar6 = (int)param_1;
  *(int *)((int)param_1 + 0x88) = *(int *)((int)param_1 + 0x88) + 1;
  puVar3 = *(undefined4 **)((int)param_1 + 0x14);
  fVar12 = _DAT_005ab284 - _DAT_004c7a64;
  *puVar3 = *(undefined4 *)((int)param_1 + 0x1c);
  fVar12 = fVar12 * _DAT_004c7274;
  puVar3[1] = *(undefined4 *)((int)param_1 + 0x20);
  fVar5 = (float)_DAT_004c7070;
  puVar3[2] = *(undefined4 *)((int)param_1 + 0x24);
  if (fVar12 < fVar5) {
    fVar12 = _DAT_004c707c;
  }
  fVar12 = fVar12 + _DAT_004c7240;
  fVar9 = (float10)thunk_FUN_004991f0();
  piVar2 = (int *)((int)param_1 + 0x88);
  fVar9 = (float10)fVar12 * (float10)_DAT_004c79c8 * fVar9 + (float10)fVar12;
  param_1 = (float)(fVar9 * (float10)_DAT_004c7c20 + (float10)_DAT_004c72b0);
  if (*piVar2 < 0x113) {
    fVar10 = (float10)*piVar2;
    fVar11 = (float10)fsin(fVar10 * (float10)_DAT_004c7c10);
    param_1 = (float)(((fVar10 * (float10)_DAT_004c7c00 + (float10)_DAT_004c7140) *
                       (fVar11 + (float10)_DAT_004c7070) * (float10)_DAT_004c7108 +
                      (float10)_DAT_004c7108) * (float10)param_1);
  }
  if (_DAT_004c776c <= param_1) {
    if (_DAT_004c73ac < param_1) {
      param_1 = 255.0;
    }
  }
  else {
    param_1 = 48.0;
  }
  iVar7 = *(int *)(*(int *)(iVar6 + 0x14) + 0x54);
  *(float *)(iVar7 + 0x1c) = (float)fVar9;
  *(float *)(iVar7 + 0x20) = (float)fVar9;
  puVar3 = *(undefined4 **)(*(int *)(iVar6 + 0x14) + 0x54);
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  iVar7 = __ftol();
  *(uint *)(*(int *)(*(int *)(iVar6 + 0x14) + 0x54) + 0x34) = iVar7 << 0x18 | 0xffffff;
  puVar3 = *(undefined4 **)(iVar6 + 0x14);
  iVar7 = puVar3[0x15];
  iVar8 = *(int *)(iVar6 + 0x88) << 6;
  *(undefined4 *)(iVar7 + 0xc) = *puVar3;
  *(undefined4 *)(iVar7 + 0x10) = puVar3[1];
  uVar4 = puVar3[2];
  *(short *)(iVar7 + 0x3c) = (short)iVar8;
  *(undefined2 *)(iVar7 + 0x38) = 0;
  *(undefined4 *)(iVar7 + 0x14) = uVar4;
  *(undefined2 *)(iVar7 + 0x3a) = 0;
  *(byte *)(iVar7 + 0x3f) = (iVar8 == -0x10000) << 4 | *(byte *)(iVar7 + 0x3f) & 0xef | 0xc;
  if (DAT_004dc854 != -1) {
    thunk_FUN_0049f7a0(DAT_004dc854,
                       (float)_DAT_004c7108 - (float)*(int *)(iVar6 + 0x88) * (float)_DAT_004c7bf0,0
                      );
    thunk_FUN_0049ea50(DAT_004dc854,&DAT_00578d24,0x44800000,0x44800000,0);
  }
  if ((0x113 < *(int *)(iVar6 + 0x88)) && (DAT_004dc854 != -1)) {
    DAT_004dc854 = -1;
  }
  if (DAT_004dc850 != -1) {
    thunk_FUN_0049f7f0(DAT_004dc850,param_1 * (float)_DAT_004c7be0 + (float)_DAT_004c7440,0);
    thunk_FUN_0049ea50(DAT_004dc850,&DAT_00578d24,0x44800000,0x44800000,0);
    if (*(int *)(iVar6 + 0x88) < 0x113) {
      fVar12 = (float)*(int *)(iVar6 + 0x88) * (float)_DAT_004c7bd0 + (float)_DAT_004c7400;
    }
    else {
      fVar12 = param_1 * (float)_DAT_004c79f8 + (float)_DAT_004c7108;
    }
    thunk_FUN_0049f750(DAT_004dc850,fVar12,0);
  }
  thunk_FUN_00486f50(*(undefined4 *)(*(int *)(iVar6 + 0x14) + 0xb4),iVar6 + 0x1c,iVar6 + 0x40,
                     param_1 * (float)_DAT_004c7908 - (float)_DAT_004c7bc0);
  fVar12 = (float)(*(int *)(iVar6 + 0x88) * 4 + -0x40);
  if ((_DAT_004c7084 <= fVar12) && ((_DAT_004c73ac < fVar12 || (_DAT_004c7134 < fVar12)))) {
    pbVar1 = (byte *)(*(int *)(*(int *)(iVar6 + 0x14) + 0xb4) + 0x21);
    *pbVar1 = *pbVar1 | 1;
    return;
  }
  return;
}


