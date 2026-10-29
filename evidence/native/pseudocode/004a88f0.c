// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004a88f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004a88f0(int param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int iVar9;
  float fVar10;
  float fVar11;
  float *pfVar12;
  int iVar13;
  float *pfVar14;
  uint uVar15;
  float *pfVar16;
  
  uVar15 = 0;
  pfVar12 = *(float **)(param_1 + 0x4c);
  if (*(int *)(param_1 + 0x58) != 0) {
    do {
      iVar9 = *(int *)(param_1 + 0x38);
      pfVar16 = (float *)((uint)*(ushort *)((int)pfVar12 + 0x12) * 0x10 + iVar9);
      iVar13 = (uint)*(ushort *)(pfVar12 + 4) * 0x10;
      fVar10 = *pfVar16 - *(float *)(iVar13 + iVar9);
      fVar11 = pfVar16[1] - *(float *)(iVar13 + 4 + iVar9);
      pfVar14 = (float *)(iVar13 + iVar9);
      fVar1 = pfVar16[2];
      fVar2 = pfVar14[2];
      pfVar16 = (float *)((uint)*(ushort *)(pfVar12 + 5) * 0x10 + iVar9);
      fVar3 = *pfVar16;
      fVar4 = *pfVar14;
      fVar5 = pfVar16[1];
      fVar6 = pfVar14[1];
      fVar7 = pfVar16[2];
      fVar8 = pfVar14[2];
      *pfVar12 = (fVar7 - fVar8) * fVar11 - (fVar5 - fVar6) * (fVar1 - fVar2);
      pfVar12[1] = (fVar1 - fVar2) * (fVar3 - fVar4) - (fVar7 - fVar8) * fVar10;
      pfVar12[2] = (fVar5 - fVar6) * fVar10 - (fVar3 - fVar4) * fVar11;
      fVar1 = SQRT(pfVar12[1] * pfVar12[1] + pfVar12[2] * pfVar12[2] + *pfVar12 * *pfVar12);
      if (_DAT_004c7084 < fVar1) {
        fVar1 = _DAT_004c707c / fVar1;
        *pfVar12 = fVar1 * *pfVar12;
        pfVar12[1] = fVar1 * pfVar12[1];
        pfVar12[2] = fVar1 * pfVar12[2];
      }
      uVar15 = uVar15 + 1;
      pfVar12[3] = -(pfVar14[1] * pfVar12[1] + pfVar12[2] * pfVar14[2] + *pfVar14 * *pfVar12);
      pfVar12 = pfVar12 + 8;
    } while (uVar15 < *(uint *)(param_1 + 0x58));
  }
  return;
}


