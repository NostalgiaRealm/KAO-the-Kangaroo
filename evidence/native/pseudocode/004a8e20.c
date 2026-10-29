// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004a8e20

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004a8e20(float *param_1,int param_2)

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
  float local_a0;
  float local_9c;
  float local_98;
  int local_7c;
  int local_78;
  uint local_70;
  float *local_6c;
  float *local_64 [3];
  uint local_58;
  uint local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  uint local_34;
  float local_30;
  float local_2c;
  float local_20;
  float local_18;
  float local_8;
  
  iVar13 = __ftol();
  puVar18 = *(ushort **)(param_2 + 0x1c8);
  local_4c = (*(float *)(param_2 + 0x10) + *(float *)(param_2 + 4)) * (float)_DAT_004c7108;
  local_6c = param_1;
  local_78 = *(int *)(param_2 + 0x1dc) + -1 + *(int *)(param_2 + 0x1d0);
  local_48 = *(float *)(param_2 + 8) - (float)_DAT_004c7030;
  local_44 = (*(float *)(param_2 + 0x18) + *(float *)(param_2 + 0xc)) * (float)_DAT_004c7108;
  if (-1 < local_78) {
    local_78 = local_78 + 1;
    do {
      puVar1 = puVar18 + 1;
      puVar18 = puVar18 + 2;
      local_70 = (uint)(*puVar1 >> 3);
      if (-1 < (int)(local_70 - 1)) {
        do {
          uVar12 = *puVar18;
          puVar16 = puVar18 + 1;
          puVar1 = puVar18 + 4;
          puVar18 = puVar18 + 7;
          if (2 < (byte)uVar12) {
            local_7c = (byte)uVar12 - 2;
            local_40 = (float)(iVar13 * iVar13);
            fVar7 = (float)iVar13;
            pfVar19 = (float *)((uint)*puVar16 * 0x10 + *(int *)(param_2 + 0x38));
            local_64[1] = (float *)((uint)*puVar1 * 0x10 + *(int *)(param_2 + 0x38));
            do {
              uVar12 = *puVar18;
              puVar18 = puVar18 + 3;
              pfVar21 = (float *)((uint)uVar12 * 0x10 + *(int *)(param_2 + 0x38));
              local_64[0] = pfVar19;
              local_64[2] = pfVar21;
              local_58 = __ftol();
              local_54 = __ftol();
              local_34 = __ftol();
              fVar9 = (*pfVar21 + *local_64[1] + *pfVar19) * _DAT_004c7138;
              fVar10 = (pfVar21[1] + local_64[1][1] + pfVar19[1]) * _DAT_004c7138;
              fVar11 = (pfVar21[2] + local_64[1][2] + pfVar19[2]) * _DAT_004c7138;
              local_a0 = fVar9 - local_4c;
              local_9c = fVar10 - local_48;
              local_98 = fVar11 - local_44;
              local_38 = local_a0 * local_a0 + local_9c * local_9c + local_98 * local_98;
              if (_DAT_004c7084 < local_38) {
                fVar22 = (float10)thunk_FUN_00418100(local_38);
                local_a0 = (float)(fVar22 * (float10)local_a0);
                local_9c = (float)(fVar22 * (float10)local_9c);
                local_98 = (float)(fVar22 * (float10)local_98);
              }
              uVar14 = (local_58 & 0xffff) >> 3;
              local_a0 = local_a0 * _DAT_004c7684;
              local_3c = (float)(&DAT_00628c7c)[uVar14];
              local_50 = (float)(&DAT_0062ac7c)[uVar14];
              local_9c = local_9c * _DAT_004c7684;
              local_98 = local_98 * _DAT_004c7684;
              uVar14 = (local_54 & 0xffff) >> 3;
              fVar3 = (float)(&DAT_00628c7c)[uVar14];
              fVar4 = (float)(&DAT_0062ac7c)[uVar14];
              uVar14 = (local_34 & 0xffff) >> 3;
              fVar5 = (float)(&DAT_00628c7c)[uVar14];
              fVar6 = (float)(&DAT_0062ac7c)[uVar14];
              ppfVar17 = local_64;
              iVar20 = 3;
              do {
                pfVar19 = *ppfVar17;
                ppfVar17 = ppfVar17 + 1;
                fVar2 = *pfVar19;
                pfVar15 = local_6c + 4;
                iVar20 = iVar20 + -1;
                local_20 = (pfVar19[1] - fVar10) * local_50 - (pfVar19[2] - fVar11) * fVar3;
                fVar8 = (pfVar19[1] - fVar10) * local_3c + (pfVar19[2] - fVar11) * fVar4;
                local_18 = fVar8 * fVar3 + (fVar2 - fVar9) * fVar4;
                local_8 = local_20 * fVar6 + local_18 * fVar5;
                local_30 = (local_18 * fVar6 - local_20 * fVar5) + fVar9;
                local_2c = local_8 + fVar10;
                *local_6c = fVar7 * *(float *)(param_2 + 0x70) * local_a0 + local_30;
                local_6c[1] = (local_9c * fVar7 -
                              local_40 * *(float *)(param_2 + 0x78) * _DAT_004c714c) *
                              *(float *)(param_2 + 0x74) + local_2c;
                local_6c[2] = fVar7 * *(float *)(param_2 + 0x70) * local_98 +
                              (fVar8 * fVar4 - (fVar2 - fVar9) * fVar3) + fVar11;
                local_6c = pfVar15;
              } while (iVar20 != 0);
              local_7c = local_7c + -1;
              pfVar19 = local_64[1];
              local_64[1] = pfVar21;
            } while (local_7c != 0);
          }
          local_70 = local_70 - 1;
        } while (local_70 != 0);
      }
      local_78 = local_78 + -1;
    } while (local_78 != 0);
  }
  return;
}


