// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401cda

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00415580(uint *param_1)

{
  float fVar1;
  uint uVar2;
  undefined1 uVar3;
  float *pfVar4;
  int iVar5;
  int iVar6;
  float *pfVar7;
  float *pfVar8;
  float *pfVar9;
  ushort *puVar10;
  uint uVar11;
  float10 fVar12;
  float10 fVar13;
  float10 fVar14;
  float fStack_20;
  float fStack_1c;
  uint uStack_c;
  
  uVar11 = *param_1;
  pfVar9 = (float *)param_1[9];
  pfVar8 = (float *)param_1[6];
  uStack_c = param_1[1];
  pfVar4 = pfVar9;
  for (iVar5 = (uVar11 & 0xfffffff) << 2; iVar5 != 0; iVar5 = iVar5 + -1) {
    *pfVar4 = 0.0;
    pfVar4 = pfVar4 + 1;
  }
  for (iVar5 = 0; iVar5 != 0; iVar5 = iVar5 + -1) {
    *(undefined1 *)pfVar4 = 0;
    pfVar4 = (float *)((int)pfVar4 + 1);
  }
  puVar10 = (ushort *)param_1[7];
  if (0 < (int)uStack_c) {
    do {
      uVar2 = param_1[6];
      iVar6 = (uint)puVar10[2] * 0x20;
      iVar5 = (uint)*puVar10 * 0x20;
      fVar12 = (float10)*(float *)(iVar6 + uVar2) - (float10)*(float *)(iVar5 + uVar2);
      fVar13 = (float10)*(float *)(iVar6 + 4 + uVar2) - (float10)*(float *)(iVar5 + 4 + uVar2);
      pfVar4 = (float *)(iVar5 + uVar2);
      fVar14 = (float10)*(float *)(iVar6 + uVar2 + 8) - (float10)pfVar4[2];
      pfVar7 = (float *)((uint)puVar10[4] * 0x20 + uVar2);
      fStack_20 = (float)-(((float10)pfVar7[2] - (float10)pfVar4[2]) * fVar13 -
                          (float10)(pfVar7[1] - pfVar4[1]) * fVar14);
      fStack_1c = (float)-((float10)(*pfVar7 - *pfVar4) * fVar14 -
                          fVar12 * ((float10)pfVar7[2] - (float10)pfVar4[2]));
      fVar12 = -(fVar12 * (float10)(pfVar7[1] - pfVar4[1]) - (float10)(*pfVar7 - *pfVar4) * fVar13);
      fVar13 = (float10)fStack_20 * (float10)fStack_20 +
               (float10)fStack_1c * (float10)fStack_1c + fVar12 * fVar12;
      if ((float10)_DAT_004c7084 < fVar13) {
        fVar13 = (float10)thunk_FUN_00418100((float)fVar13);
        fStack_20 = (float)(fVar13 * (float10)fStack_20);
        fStack_1c = (float)(fVar13 * (float10)fStack_1c);
        fVar12 = fVar13 * (float10)(float)fVar12;
      }
      pfVar4 = pfVar9 + (uint)*puVar10 * 4;
      *pfVar4 = fStack_20 + *pfVar4;
      pfVar4[1] = fStack_1c + pfVar4[1];
      pfVar4[2] = (float)(fVar12 + (float10)pfVar4[2]);
      pfVar4 = pfVar9 + (uint)puVar10[2] * 4;
      *pfVar4 = fStack_20 + *pfVar4;
      pfVar4[1] = fStack_1c + pfVar4[1];
      pfVar4[2] = (float)(fVar12 + (float10)pfVar4[2]);
      pfVar4 = pfVar9 + (uint)puVar10[4] * 4;
      *pfVar4 = fStack_20 + *pfVar4;
      pfVar4[1] = fStack_1c + pfVar4[1];
      pfVar4[2] = (float)(fVar12 + (float10)pfVar4[2]);
      uStack_c = uStack_c - 1;
      puVar10 = puVar10 + 8;
    } while (uStack_c != 0);
  }
  if (0 < (int)uVar11) {
    do {
      fVar1 = SQRT(pfVar9[1] * pfVar9[1] + pfVar9[2] * pfVar9[2] + *pfVar9 * *pfVar9);
      if (fVar1 <= (float)_DAT_004c7280) {
        pfVar8[7] = -1.7014118e+38;
      }
      else {
        DAT_00647e38 = (int)ROUND((*pfVar9 * _DAT_004c73c4) / fVar1 - _DAT_004ce1f4);
        fVar1 = *(float *)(&DAT_00521d54 + DAT_00647e38 * 4);
        DAT_00647e38 = (int)ROUND((float)*(byte *)((int)param_1 + 0xa6) * fVar1 - _DAT_004ce1f4);
        *(undefined1 *)((int)pfVar8 + 0x1e) = (undefined1)DAT_00647e38;
        DAT_00647e38 = (int)ROUND((float)*(byte *)((int)param_1 + 0xa5) * fVar1 - _DAT_004ce1f4);
        *(undefined1 *)((int)pfVar8 + 0x1d) = (undefined1)DAT_00647e38;
        DAT_00647e38 = (int)ROUND((float)(byte)param_1[0x29] * fVar1 - _DAT_004ce1f4);
        uVar3 = (undefined1)DAT_00647e38;
        *(undefined1 *)((int)pfVar8 + 0x1f) = 0xff;
        *(undefined1 *)(pfVar8 + 7) = uVar3;
      }
      if (DAT_00578e20 != 0) {
        *pfVar8 = *pfVar9 * (float)_DAT_004c73b8 + *pfVar8;
        pfVar8[1] = pfVar9[1] * (float)_DAT_004c73b8 + pfVar8[1];
        pfVar8[2] = pfVar9[2] * (float)_DAT_004c73b8 + pfVar8[2];
      }
      pfVar8 = pfVar8 + 8;
      pfVar9 = pfVar9 + 4;
      uVar11 = uVar11 - 1;
    } while (uVar11 != 0);
  }
  if (DAT_00578e20 != 0) {
    thunk_FUN_004954a0(param_1[6],*param_1);
    thunk_FUN_004953b0(param_1[6],*param_1);
  }
  return;
}


