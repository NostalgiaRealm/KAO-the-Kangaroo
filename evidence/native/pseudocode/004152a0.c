// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004152a0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004152a0(uint *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float *pfVar7;
  int iVar8;
  int iVar9;
  float *pfVar10;
  uint uVar11;
  undefined4 *puVar12;
  ushort *puVar13;
  uint local_2c;
  float local_20;
  float local_1c;
  
  uVar11 = *param_1;
  local_2c = param_1[1];
  puVar1 = (undefined4 *)param_1[9];
  puVar12 = puVar1;
  for (iVar8 = (uVar11 & 0xfffffff) << 2; iVar8 != 0; iVar8 = iVar8 + -1) {
    *puVar12 = 0;
    puVar12 = puVar12 + 1;
  }
  for (iVar8 = 0; iVar8 != 0; iVar8 = iVar8 + -1) {
    *(undefined1 *)puVar12 = 0;
    puVar12 = (undefined4 *)((int)puVar12 + 1);
  }
  puVar13 = (ushort *)param_1[7];
  if (0 < (int)local_2c) {
    do {
      uVar2 = param_1[6];
      iVar8 = (uint)*puVar13 * 0x20;
      fVar3 = *(float *)((uint)puVar13[2] * 0x20 + uVar2) - *(float *)(iVar8 + uVar2);
      iVar9 = (uint)puVar13[2] * 0x20 + uVar2;
      pfVar7 = (float *)(iVar8 + uVar2);
      fVar4 = *(float *)(iVar9 + 4) - pfVar7[1];
      pfVar10 = (float *)((uint)puVar13[4] * 0x20 + uVar2);
      fVar5 = *(float *)(iVar9 + 8) - pfVar7[2];
      fVar6 = -((pfVar10[2] - pfVar7[2]) * fVar4 - (pfVar10[1] - pfVar7[1]) * fVar5);
      local_20 = -((*pfVar10 - *pfVar7) * fVar5 - fVar3 * (pfVar10[2] - pfVar7[2]));
      local_1c = -(fVar3 * (pfVar10[1] - pfVar7[1]) - (*pfVar10 - *pfVar7) * fVar4);
      fVar3 = SQRT(fVar6 * fVar6 + local_20 * local_20 + local_1c * local_1c);
      if (_DAT_004c7084 < fVar3) {
        fVar3 = _DAT_004c707c / fVar3;
        fVar6 = fVar3 * fVar6;
        local_20 = fVar3 * local_20;
        local_1c = fVar3 * local_1c;
      }
      pfVar7 = (float *)(puVar1 + (uint)*puVar13 * 4);
      *pfVar7 = fVar6 + *pfVar7;
      pfVar7[1] = local_20 + pfVar7[1];
      pfVar7[2] = local_1c + pfVar7[2];
      pfVar7 = (float *)(puVar1 + (uint)puVar13[2] * 4);
      *pfVar7 = fVar6 + *pfVar7;
      pfVar7[1] = local_20 + pfVar7[1];
      pfVar7[2] = local_1c + pfVar7[2];
      pfVar7 = (float *)(puVar1 + (uint)puVar13[4] * 4);
      *pfVar7 = fVar6 + *pfVar7;
      pfVar7[1] = local_20 + pfVar7[1];
      pfVar7[2] = local_1c + pfVar7[2];
      local_2c = local_2c - 1;
      puVar13 = puVar13 + 8;
    } while (local_2c != 0);
  }
  if (0 < (int)uVar11) {
    pfVar7 = (float *)(puVar1 + 2);
    do {
      fVar3 = SQRT(*pfVar7 * *pfVar7 + pfVar7[-1] * pfVar7[-1] + pfVar7[-2] * pfVar7[-2]);
      if (_DAT_004c7084 < fVar3) {
        fVar3 = _DAT_004c707c / fVar3;
        pfVar7[-2] = fVar3 * pfVar7[-2];
        pfVar7[-1] = fVar3 * pfVar7[-1];
        *pfVar7 = fVar3 * *pfVar7;
      }
      pfVar7 = pfVar7 + 4;
      uVar11 = uVar11 - 1;
    } while (uVar11 != 0);
  }
  return;
}


