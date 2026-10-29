// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004acfd0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004acfd0(int param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  int iVar11;
  float *pfVar12;
  float *pfVar13;
  int iVar14;
  float *pfVar15;
  uint uVar16;
  
  if ((((float)_DAT_004c7650 < ABS(*(float *)(param_1 + 0x120) - *(float *)(param_1 + 300))) ||
      ((float)_DAT_004c7650 < ABS(*(float *)(param_1 + 0x124) - *(float *)(param_1 + 0x130)))) ||
     ((float)_DAT_004c7650 < ABS(*(float *)(param_1 + 0x128) - *(float *)(param_1 + 0x134)))) {
    uVar16 = 0;
    if (*(int *)(param_1 + 0x44) != 0) {
      iVar14 = 0;
      do {
        pfVar13 = (float *)(*(int *)(param_1 + 0x114) + iVar14);
        iVar11 = *(int *)(param_1 + 0x114) + iVar14;
        pfVar12 = (float *)(iVar14 + *(int *)(param_1 + 0x38));
        uVar16 = uVar16 + 1;
        iVar14 = iVar14 + 0x10;
        *pfVar12 = *(float *)(param_1 + 0x120) + *pfVar13;
        pfVar12[1] = *(float *)(iVar11 + 4) + *(float *)(param_1 + 0x124);
        pfVar12[2] = *(float *)(iVar11 + 8) + *(float *)(param_1 + 0x128);
      } while (uVar16 < *(uint *)(param_1 + 0x44));
    }
    thunk_FUN_004a7cf0(param_1);
    *(undefined4 *)(param_1 + 300) = *(undefined4 *)(param_1 + 0x120);
    *(undefined4 *)(param_1 + 0x130) = *(undefined4 *)(param_1 + 0x124);
    *(undefined4 *)(param_1 + 0x134) = *(undefined4 *)(param_1 + 0x128);
    if (param_2 != 0) {
      pfVar13 = *(float **)(param_1 + 0x4c);
      uVar16 = 0;
      if (*(int *)(param_1 + 0x58) != 0) {
        do {
          iVar14 = *(int *)(param_1 + 0x38);
          pfVar12 = (float *)((uint)*(ushort *)((int)pfVar13 + 0x12) * 0x10 + iVar14);
          iVar11 = (uint)*(ushort *)(pfVar13 + 4) * 0x10;
          fVar9 = *pfVar12 - *(float *)(iVar11 + iVar14);
          fVar10 = pfVar12[1] - *(float *)(iVar11 + 4 + iVar14);
          pfVar15 = (float *)(iVar11 + iVar14);
          fVar1 = pfVar12[2];
          fVar2 = pfVar15[2];
          pfVar12 = (float *)((uint)*(ushort *)(pfVar13 + 5) * 0x10 + iVar14);
          fVar3 = *pfVar12;
          fVar4 = *pfVar15;
          fVar5 = pfVar12[1];
          fVar6 = pfVar15[1];
          fVar7 = pfVar12[2];
          fVar8 = pfVar15[2];
          *pfVar13 = (fVar7 - fVar8) * fVar10 - (fVar5 - fVar6) * (fVar1 - fVar2);
          pfVar13[1] = (fVar1 - fVar2) * (fVar3 - fVar4) - (fVar7 - fVar8) * fVar9;
          pfVar13[2] = (fVar5 - fVar6) * fVar9 - (fVar3 - fVar4) * fVar10;
          fVar1 = SQRT(pfVar13[1] * pfVar13[1] + pfVar13[2] * pfVar13[2] + *pfVar13 * *pfVar13);
          if (_DAT_004c7084 < fVar1) {
            fVar1 = _DAT_004c707c / fVar1;
            *pfVar13 = fVar1 * *pfVar13;
            pfVar13[1] = fVar1 * pfVar13[1];
            pfVar13[2] = fVar1 * pfVar13[2];
          }
          uVar16 = uVar16 + 1;
          pfVar13[3] = -(*pfVar15 * *pfVar13 + pfVar13[1] * pfVar15[1] + pfVar15[2] * pfVar13[2]);
          pfVar13 = pfVar13 + 8;
        } while (uVar16 < *(uint *)(param_1 + 0x58));
      }
    }
    *(undefined4 *)(param_1 + 0x1bc) = 1;
  }
  return;
}


