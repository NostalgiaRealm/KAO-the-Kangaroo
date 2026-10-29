// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047f040

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047f040(uint *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  float fVar3;
  undefined4 uVar4;
  float10 fVar5;
  uint *puVar6;
  ushort uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  float10 fVar13;
  float10 fVar14;
  float10 fVar15;
  
  puVar6 = param_1;
  thunk_FUN_00499f90(param_1[0x26],param_1 + 10);
  fsin((float10)(int)param_1[0x22] * (float10)_DAT_004c7a38);
  uVar7 = __ftol();
  fsin(extraout_ST0 * (float10)_DAT_004c7a28);
  uVar7 = __ftol((float)uVar7);
  fsin(extraout_ST0_00 * (float10)_DAT_004c7a18);
  uVar7 = __ftol((float)uVar7);
  thunk_FUN_00499f20(param_1[0x26],(float)uVar7);
  fVar13 = (float10)fcos((float10)(int)param_1[0x22] * (float10)_DAT_004c7a08);
  thunk_FUN_00499f60(param_1[0x26],
                     (float)((float10)param_1[0x14] *
                            (fVar13 + (float10)_DAT_004c7070 + (float10)_DAT_004c7070)));
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    thunk_FUN_0047ef60(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  param_1[0x22] = param_1[0x22] + 1;
  param_1[0x25] = param_1[0x25] + 1;
  param_1 = (uint *)(((float)_DAT_004c7070 - (float)param_1[0x15] / (float)(int)param_1[0x14]) *
                     (float)_DAT_004c74a0 * (float)_DAT_004c79f8 + (float)_DAT_004c7108);
  if ((float)param_1 < _DAT_004c7084) {
    param_1 = (uint *)0x0;
  }
  if ((float)_DAT_004c7070 < (float)param_1) {
    param_1 = (uint *)0x3f800000;
  }
  thunk_FUN_0049f750(puVar6[0x27],param_1,0);
  uVar11 = 0;
  if (*puVar6 != 0) {
    iVar8 = __ftol();
    iVar12 = 0;
    do {
      *(int *)(iVar12 + 0x48 + puVar6[5]) = *(int *)(iVar12 + 0x48 + puVar6[5]) + 1;
      puVar1 = (undefined4 *)(iVar12 + puVar6[5]);
      uVar2 = *puVar1;
      fVar3 = (float)puVar1[1];
      fVar14 = (float10)fcos((float10)*(int *)(iVar12 + 0x48 + puVar6[5]) *
                             (float10)(float)puVar1[0xf] * (float10)_DAT_004c79e8);
      uVar4 = puVar1[2];
      fVar13 = (float10)_DAT_004c7070;
      fVar5 = (float10)_DAT_004c72a0;
      thunk_FUN_004991f0();
      iVar9 = __ftol();
      iVar10 = *(int *)(iVar12 + puVar6[5] + 0x54);
      fVar15 = (float10)fcos((float10)*(int *)(iVar12 + 0x48 + puVar6[5]) * (float10)_DAT_004c79d8);
      *(short *)(iVar10 + 0x12) = (short)iVar9;
      *(undefined4 *)(iVar10 + 4) = uVar2;
      *(float *)(iVar10 + 8) = (float)((fVar14 + fVar13) * fVar5 + (float10)fVar3);
      *(undefined4 *)(iVar10 + 0xc) = uVar4;
      *(undefined2 *)(iVar10 + 0x10) = 0;
      *(undefined2 *)(iVar10 + 0x14) = 0;
      *(byte *)(iVar10 + 0x6d) = (iVar9 == -0x10000) << 4 | *(byte *)(iVar10 + 0x6d) & 0x87;
      *(float *)(iVar10 + 0x20) =
           (float)(((fVar15 + (float10)_DAT_004c7070) * (float10)_DAT_004c79c8 +
                   (float10)_DAT_004c7140) * (float10)_DAT_004c7350);
      iVar10 = puVar6[5] + iVar12;
      iVar12 = iVar12 + 0x60;
      uVar11 = uVar11 + 1;
      *(uint *)(*(int *)(iVar10 + 0x54) + 0x18) =
           *(uint *)(iVar10 + 0x44) & 0xffffff | iVar8 << 0x18;
    } while (uVar11 < *puVar6);
  }
  if ((puVar6[0x19] != 0) &&
     (uVar11 = puVar6[0x15], puVar6[0x15] = uVar11 + 1, puVar6[0x14] < uVar11 + 1)) {
    thunk_FUN_004790a0(puVar6,1);
  }
  return;
}


