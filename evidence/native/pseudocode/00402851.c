// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402851

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a8e20(float *param_1,int param_2)

{
  ushort *puVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  ushort uVar12;
  int iVar13;
  uint uVar14;
  float *pfVar15;
  ushort *puVar16;
  float **ppfVar17;
  ushort *puVar18;
  float *pfVar19;
  int iVar20;
  float *pfVar21;
  float10 fVar22;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  int iStack_7c;
  int iStack_78;
  uint uStack_70;
  float *pfStack_6c;
  float *apfStack_64 [3];
  uint uStack_58;
  uint uStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  uint uStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_20;
  float fStack_18;
  float fStack_8;
  
  iVar13 = __ftol();
  puVar18 = *(ushort **)(param_2 + 0x1c8);
  fStack_4c = (*(float *)(param_2 + 0x10) + *(float *)(param_2 + 4)) * (float)_DAT_004c7108;
  pfStack_6c = param_1;
  iStack_78 = *(int *)(param_2 + 0x1dc) + -1 + *(int *)(param_2 + 0x1d0);
  fStack_48 = *(float *)(param_2 + 8) - (float)_DAT_004c7030;
  fStack_44 = (*(float *)(param_2 + 0x18) + *(float *)(param_2 + 0xc)) * (float)_DAT_004c7108;
  if (-1 < iStack_78) {
    iStack_78 = iStack_78 + 1;
    do {
      puVar1 = puVar18 + 1;
      puVar18 = puVar18 + 2;
      uStack_70 = (uint)(*puVar1 >> 3);
      if (-1 < (int)(uStack_70 - 1)) {
        do {
          uVar12 = *puVar18;
          puVar16 = puVar18 + 1;
          puVar1 = puVar18 + 4;
          puVar18 = puVar18 + 7;
          if (2 < (byte)uVar12) {
            iStack_7c = (byte)uVar12 - 2;
            fStack_40 = (float)(iVar13 * iVar13);
            fVar7 = (float)iVar13;
            pfVar19 = (float *)((uint)*puVar16 * 0x10 + *(int *)(param_2 + 0x38));
            apfStack_64[1] = (float *)((uint)*puVar1 * 0x10 + *(int *)(param_2 + 0x38));
            do {
              uVar12 = *puVar18;
              puVar18 = puVar18 + 3;
              pfVar21 = (float *)((uint)uVar12 * 0x10 + *(int *)(param_2 + 0x38));
              apfStack_64[0] = pfVar19;
              apfStack_64[2] = pfVar21;
              uStack_58 = __ftol();
              uStack_54 = __ftol();
              uStack_34 = __ftol();
              fVar9 = (*pfVar21 + *apfStack_64[1] + *pfVar19) * _DAT_004c7138;
              fVar10 = (pfVar21[1] + apfStack_64[1][1] + pfVar19[1]) * _DAT_004c7138;
              fVar11 = (pfVar21[2] + apfStack_64[1][2] + pfVar19[2]) * _DAT_004c7138;
              fStack_a0 = fVar9 - fStack_4c;
              fStack_9c = fVar10 - fStack_48;
              fStack_98 = fVar11 - fStack_44;
              fStack_38 = fStack_a0 * fStack_a0 + fStack_9c * fStack_9c + fStack_98 * fStack_98;
              if (_DAT_004c7084 < fStack_38) {
                fVar22 = (float10)thunk_FUN_00418100(fStack_38);
                fStack_a0 = (float)(fVar22 * (float10)fStack_a0);
                fStack_9c = (float)(fVar22 * (float10)fStack_9c);
                fStack_98 = (float)(fVar22 * (float10)fStack_98);
              }
              uVar14 = (uStack_58 & 0xffff) >> 3;
              fStack_a0 = fStack_a0 * _DAT_004c7684;
              fStack_3c = (float)(&DAT_00628c7c)[uVar14];
              fStack_50 = (float)(&DAT_0062ac7c)[uVar14];
              fStack_9c = fStack_9c * _DAT_004c7684;
              fStack_98 = fStack_98 * _DAT_004c7684;
              uVar14 = (uStack_54 & 0xffff) >> 3;
              fVar3 = (float)(&DAT_00628c7c)[uVar14];
              fVar4 = (float)(&DAT_0062ac7c)[uVar14];
              uVar14 = (uStack_34 & 0xffff) >> 3;
              fVar5 = (float)(&DAT_00628c7c)[uVar14];
              fVar6 = (float)(&DAT_0062ac7c)[uVar14];
              ppfVar17 = apfStack_64;
              iVar20 = 3;
              do {
                pfVar19 = *ppfVar17;
                ppfVar17 = ppfVar17 + 1;
                fVar2 = *pfVar19;
                pfVar15 = pfStack_6c + 4;
                iVar20 = iVar20 + -1;
                fStack_20 = (pfVar19[1] - fVar10) * fStack_50 - (pfVar19[2] - fVar11) * fVar3;
                fVar8 = (pfVar19[1] - fVar10) * fStack_3c + (pfVar19[2] - fVar11) * fVar4;
                fStack_18 = fVar8 * fVar3 + (fVar2 - fVar9) * fVar4;
                fStack_8 = fStack_20 * fVar6 + fStack_18 * fVar5;
                fStack_30 = (fStack_18 * fVar6 - fStack_20 * fVar5) + fVar9;
                fStack_2c = fStack_8 + fVar10;
                *pfStack_6c = fVar7 * *(float *)(param_2 + 0x70) * fStack_a0 + fStack_30;
                pfStack_6c[1] =
                     (fStack_9c * fVar7 - fStack_40 * *(float *)(param_2 + 0x78) * _DAT_004c714c) *
                     *(float *)(param_2 + 0x74) + fStack_2c;
                pfStack_6c[2] =
                     fVar7 * *(float *)(param_2 + 0x70) * fStack_98 +
                     (fVar8 * fVar4 - (fVar2 - fVar9) * fVar3) + fVar11;
                pfStack_6c = pfVar15;
              } while (iVar20 != 0);
              iStack_7c = iStack_7c + -1;
              pfVar19 = apfStack_64[1];
              apfStack_64[1] = pfVar21;
            } while (iStack_7c != 0);
          }
          uStack_70 = uStack_70 - 1;
        } while (uStack_70 != 0);
      }
      iStack_78 = iStack_78 + -1;
    } while (iStack_78 != 0);
  }
  return;
}


