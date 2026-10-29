// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00485ac0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00485ac0(uint *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  float10 fVar8;
  float fVar9;
  uint *puVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  float *pfVar14;
  int iVar15;
  
  puVar10 = param_1;
  uVar13 = param_1[0x22] + 1;
  param_1[0x22] = uVar13;
  if (0x1e < (int)uVar13) {
    thunk_FUN_004790a0(param_1,1);
    return;
  }
  uVar11 = *param_1;
  param_1 = (uint *)0x0;
  if (uVar11 != 0) {
    uVar11 = (int)uVar13 / 2 & 7;
    iVar15 = 0;
    do {
      pfVar14 = (float *)(iVar15 + puVar10[5]);
      *pfVar14 = pfVar14[3] + *pfVar14;
      pfVar14[1] = pfVar14[4] + pfVar14[1];
      pfVar14[2] = pfVar14[5] + pfVar14[2];
      thunk_FUN_00478eb0(pfVar14 + 3,pfVar14 + 3,pfVar14 + 6);
      pfVar14[0x12] = (float)((int)pfVar14[0x12] + 1);
      puVar1 = (undefined4 *)(iVar15 + puVar10[5]);
      uVar2 = *puVar1;
      uVar3 = puVar1[1];
      uVar4 = puVar1[2];
      iVar5 = puVar1[0x15];
      if (uVar11 == (int)uVar13 / 2) {
        *(undefined4 *)(iVar5 + 0x28) = 0;
        fVar8 = (float10)_DAT_004c79c8;
        *(undefined4 *)(iVar5 + 0x30) = 0x3f000000;
        *(float *)(iVar5 + 0x24) = (float)((float10)uVar11 * fVar8);
        *(float *)(iVar5 + 0x2c) = (float)((float10)(uVar11 + 1) * (float10)_DAT_004c79c8);
      }
      else {
        *(undefined4 *)(iVar5 + 0x28) = 0x3f000000;
        fVar8 = (float10)_DAT_004c79c8;
        *(undefined4 *)(iVar5 + 0x30) = 0x3f800000;
        *(float *)(iVar5 + 0x24) = (float)((float10)uVar11 * fVar8);
        *(float *)(iVar5 + 0x2c) = (float)((float10)(uVar11 + 1) * (float10)_DAT_004c79c8);
      }
      iVar12 = *(int *)(iVar15 + 0x48 + puVar10[5]);
      iVar5 = iVar15 + puVar10[5];
      *(undefined4 *)(iVar5 + 0x44) = 0xffffffff;
      iVar6 = *(int *)(iVar15 + 0x54 + puVar10[5]);
      fVar9 = (float)iVar12 * *(float *)(iVar5 + 0x3c) * _DAT_004c7134 + _DAT_004c7114;
      *(float *)(iVar6 + 0x1c) = fVar9;
      *(float *)(iVar6 + 0x20) = fVar9;
      puVar1 = *(undefined4 **)(iVar15 + 0x54 + puVar10[5]);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      iVar5 = *(int *)(iVar15 + 0x54 + puVar10[5]);
      *(undefined2 *)(iVar5 + 0x38) = 0;
      *(undefined2 *)(iVar5 + 0x3a) = 0;
      *(undefined2 *)(iVar5 + 0x3c) = 0;
      *(undefined4 *)(iVar5 + 0xc) = uVar2;
      *(undefined4 *)(iVar5 + 0x10) = uVar3;
      *(undefined4 *)(iVar5 + 0x14) = uVar4;
      *(byte *)(iVar5 + 0x3f) = *(byte *)(iVar5 + 0x3f) | 0x1c;
      uVar7 = *(uint *)(iVar15 + 0x44 + puVar10[5]);
      iVar5 = iVar15 + puVar10[5];
      iVar12 = __ftol();
      iVar15 = iVar15 + 0x60;
      *(uint *)(*(int *)(iVar5 + 0x54) + 0x34) = uVar7 & 0xffffff | iVar12 << 0x18;
      param_1 = (uint *)((int)param_1 + 1);
    } while (param_1 < *puVar10);
  }
  return;
}


