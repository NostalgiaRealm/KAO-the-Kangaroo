// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004acd70

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004acd70(int param_1,int param_2)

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
  uint uVar13;
  int iVar14;
  float *pfVar15;
  float *pfVar16;
  
  if (((*(uint *)(param_1 + 0x34) & 0x100000) == 0) || (*(int *)(param_1 + 0x10c) != 0)) {
    uVar13 = 0;
  }
  else {
    uVar13 = DAT_00557d3c & 3;
  }
  iVar9 = *(int *)(param_1 + 0x104);
  if (((*(int *)(param_1 + 0x28) != iVar9) ||
      (*(int *)(param_1 + 0x2c) != *(int *)(param_1 + 0x100))) ||
     (*(uint *)(param_1 + 0x30) != uVar13)) {
    *(uint *)(param_1 + 0x30) = uVar13;
    *(int *)(param_1 + 0x28) = iVar9;
    *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(param_1 + 0x100);
    thunk_FUN_00451420(*(int *)(param_1 + 0xfc) + iVar9 * 0x7c,*(undefined4 *)(param_1 + 0x100),
                       uVar13);
    iVar9 = param_1 + 0xb8;
    thunk_FUN_00451640(iVar9,*(int *)(param_1 + 0xfc) + *(int *)(param_1 + 0x104) * 0x7c);
    thunk_FUN_0042cef0(iVar9,param_1 + 0x120);
    thunk_FUN_00494e60(*(undefined4 *)(param_1 + 0x38),*(undefined4 *)(param_1 + 0x114),iVar9,
                       *(undefined4 *)(param_1 + 0x44));
    if (param_2 != 0) {
      pfVar12 = *(float **)(param_1 + 0x4c);
      uVar13 = 0;
      if (*(int *)(param_1 + 0x58) != 0) {
        do {
          iVar9 = *(int *)(param_1 + 0x38);
          pfVar16 = (float *)((uint)*(ushort *)((int)pfVar12 + 0x12) * 0x10 + iVar9);
          iVar14 = (uint)*(ushort *)(pfVar12 + 4) * 0x10;
          fVar10 = *pfVar16 - *(float *)(iVar14 + iVar9);
          fVar11 = pfVar16[1] - *(float *)(iVar14 + 4 + iVar9);
          pfVar15 = (float *)(iVar14 + iVar9);
          fVar1 = pfVar16[2];
          fVar2 = pfVar15[2];
          pfVar16 = (float *)((uint)*(ushort *)(pfVar12 + 5) * 0x10 + iVar9);
          fVar3 = *pfVar16;
          fVar4 = *pfVar15;
          fVar5 = pfVar16[1];
          fVar6 = pfVar15[1];
          fVar7 = pfVar16[2];
          fVar8 = pfVar15[2];
          *pfVar12 = (fVar7 - fVar8) * fVar11 - (fVar5 - fVar6) * (fVar1 - fVar2);
          pfVar12[1] = (fVar1 - fVar2) * (fVar3 - fVar4) - (fVar7 - fVar8) * fVar10;
          pfVar12[2] = (fVar5 - fVar6) * fVar10 - (fVar3 - fVar4) * fVar11;
          fVar1 = SQRT(pfVar12[2] * pfVar12[2] + *pfVar12 * *pfVar12 + pfVar12[1] * pfVar12[1]);
          if (_DAT_004c7084 < fVar1) {
            fVar1 = _DAT_004c707c / fVar1;
            *pfVar12 = fVar1 * *pfVar12;
            pfVar12[1] = fVar1 * pfVar12[1];
            pfVar12[2] = fVar1 * pfVar12[2];
          }
          uVar13 = uVar13 + 1;
          pfVar12[3] = -(pfVar12[1] * pfVar15[1] + pfVar15[2] * pfVar12[2] + *pfVar12 * *pfVar15);
          pfVar12 = pfVar12 + 8;
        } while (uVar13 < *(uint *)(param_1 + 0x58));
      }
    }
    *(undefined4 *)(param_1 + 0x1bc) = 1;
  }
  return;
}


