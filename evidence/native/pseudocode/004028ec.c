// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004028ec

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_004a1900(void)

{
  float fVar1;
  float fVar2;
  uint uVar3;
  uint uVar4;
  undefined1 uVar5;
  undefined4 *puVar6;
  float *pfVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 *puVar12;
  int iVar13;
  undefined4 *puVar14;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  
  iVar9 = 1;
  pfVar7 = (float *)&DAT_005f1e60;
  iVar13 = 0;
  fVar1 = DAT_005f1e40;
  do {
    if (*pfVar7 < fVar1) {
      fVar1 = *pfVar7;
      iVar13 = iVar9;
    }
    pfVar7 = pfVar7 + 8;
    iVar9 = iVar9 + 1;
  } while ((int)pfVar7 < 0x5f1ec0);
  do {
    iVar9 = iVar13;
    iVar13 = iVar9 + 1;
    if (iVar13 == 4) {
      iVar13 = 0;
    }
    fVar1 = (&DAT_005f1e40)[iVar13 * 8];
  } while (fVar1 < _DAT_004c7118);
  if (_DAT_004c7e34 < fVar1) {
    fVar1 = (fVar1 - _DAT_004c7118) / (fVar1 - (&DAT_005f1e40)[iVar9 * 8]);
    _DAT_005f1d40 = 0x42000000;
    DAT_005f1d38 = ((float)(&DAT_005f1e38)[iVar9 * 8] - (float)(&DAT_005f1e38)[iVar13 * 8]) * fVar1
                   + (float)(&DAT_005f1e38)[iVar13 * 8];
    DAT_005f1d3c = ((float)(&DAT_005f1e3c)[iVar9 * 8] - (float)(&DAT_005f1e3c)[iVar13 * 8]) * fVar1
                   + (float)(&DAT_005f1e3c)[iVar13 * 8];
    DAT_005f1d4c = __ftol();
    DAT_005f1d4d = __ftol();
    DAT_005f1d4e = __ftol();
    DAT_005f1d4f = __ftol();
    _DAT_005f1d50 =
         (float)(((float10)(float)(&DAT_005f1e50)[iVar9 * 8] -
                 (float10)(float)(&DAT_005f1e50)[iVar13 * 8]) * extraout_ST0 +
                (float10)(float)(&DAT_005f1e50)[iVar13 * 8]);
    _DAT_005f1d54 =
         (float)(((float10)(float)(&DAT_005f1e54)[iVar9 * 8] -
                 (float10)(float)(&DAT_005f1e54)[iVar13 * 8]) * extraout_ST0 +
                (float10)(float)(&DAT_005f1e54)[iVar13 * 8]);
    _DAT_005f1d44 =
         (float)DAT_00632c88 * _DAT_004c714c + (float)DAT_00632c88 * DAT_005f1d38 * _DAT_004c7e30;
    _DAT_005f1d48 =
         (float)DAT_00628c74 * _DAT_004c714c - (float)DAT_00628c74 * DAT_005f1d3c * _DAT_004c7e2c;
    puVar6 = &DAT_005f1d58;
    iVar9 = 1;
  }
  else {
    puVar6 = &DAT_005f1d38;
    iVar9 = 0;
  }
  do {
    iVar11 = iVar9;
    iVar10 = iVar13;
    iVar9 = iVar11 + 1;
    iVar13 = iVar10 + 1;
    puVar12 = &DAT_005f1e38 + iVar10 * 8;
    puVar14 = puVar6;
    for (iVar8 = 8; iVar8 != 0; iVar8 = iVar8 + -1) {
      *puVar14 = *puVar12;
      puVar12 = puVar12 + 1;
      puVar14 = puVar14 + 1;
    }
    if (iVar13 == 4) {
      iVar13 = 0;
    }
    fVar1 = (&DAT_005f1e40)[iVar13 * 8];
    puVar6 = puVar6 + 8;
  } while (_DAT_004c7e34 <= fVar1);
  if (fVar1 < _DAT_004c7118) {
    iVar8 = iVar9 * 0x20;
    fVar1 = ((&DAT_005f1e40)[iVar10 * 8] - _DAT_004c7118) / ((&DAT_005f1e40)[iVar10 * 8] - fVar1);
    *(undefined4 *)(&DAT_005f1d40 + iVar8) = 0x42000000;
    (&DAT_005f1d38)[iVar9 * 8] =
         ((float)(&DAT_005f1e38)[iVar13 * 8] - (float)(&DAT_005f1e38)[iVar10 * 8]) * fVar1 +
         (float)(&DAT_005f1e38)[iVar10 * 8];
    (&DAT_005f1d3c)[iVar9 * 8] =
         ((float)(&DAT_005f1e3c)[iVar13 * 8] - (float)(&DAT_005f1e3c)[iVar10 * 8]) * fVar1 +
         (float)(&DAT_005f1e3c)[iVar10 * 8];
    uVar5 = __ftol();
    (&DAT_005f1d4c)[iVar8] = uVar5;
    uVar5 = __ftol();
    (&DAT_005f1d4d)[iVar8] = uVar5;
    uVar5 = __ftol();
    (&DAT_005f1d4e)[iVar8] = uVar5;
    uVar5 = __ftol();
    fVar1 = (float)(&DAT_005f1e50)[iVar13 * 8];
    fVar2 = (float)(&DAT_005f1e50)[iVar10 * 8];
    (&DAT_005f1d4f)[iVar8] = uVar5;
    *(float *)(&DAT_005f1d50 + iVar8) =
         (float)(((float10)fVar1 - (float10)fVar2) * extraout_ST0_00 +
                (float10)(float)(&DAT_005f1e50)[iVar10 * 8]);
    uVar4 = DAT_00632c88;
    uVar3 = DAT_00628c74;
    *(float *)(&DAT_005f1d54 + iVar8) =
         (float)(((float10)(float)(&DAT_005f1e54)[iVar13 * 8] -
                 (float10)(float)(&DAT_005f1e54)[iVar10 * 8]) * extraout_ST0_00 +
                (float10)(float)(&DAT_005f1e54)[iVar10 * 8]);
    *(float *)(&DAT_005f1d44 + iVar8) =
         (float)uVar4 * _DAT_004c714c + (float)uVar4 * (&DAT_005f1d38)[iVar9 * 8] * _DAT_004c7e30;
    *(float *)(&DAT_005f1d48 + iVar8) =
         (float)uVar3 * _DAT_004c714c - (float)uVar3 * (&DAT_005f1d3c)[iVar9 * 8] * _DAT_004c7e2c;
    return iVar11 + 2;
  }
  puVar6 = &DAT_005f1e38 + iVar13 * 8;
  puVar12 = &DAT_005f1d38 + iVar9 * 8;
  for (iVar8 = 8; iVar8 != 0; iVar8 = iVar8 + -1) {
    *puVar12 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar12 = puVar12 + 1;
  }
  return iVar11 + 2;
}


