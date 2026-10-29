// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402b44

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a8a60(undefined4 *param_1,uint param_2)

{
  int iVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  undefined2 uVar6;
  float *pfVar7;
  int iVar8;
  int iVar9;
  float *pfVar10;
  ushort *puVar11;
  byte *pbVar12;
  undefined4 *puVar13;
  uint uVar14;
  float10 fVar15;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  
  iVar5 = param_2;
  uVar14 = *(uint *)(param_2 + 0x44);
  iVar1 = *(int *)(param_2 + 0x58);
  puVar13 = param_1;
  for (iVar8 = (uVar14 & 0xfffffff) << 2; iVar8 != 0; iVar8 = iVar8 + -1) {
    *puVar13 = 0;
    puVar13 = puVar13 + 1;
  }
  for (iVar8 = 0; iVar8 != 0; iVar8 = iVar8 + -1) {
    *(undefined1 *)puVar13 = 0;
    puVar13 = (undefined4 *)((int)puVar13 + 1);
  }
  if (0 < iVar1) {
    puVar11 = (ushort *)(*(int *)(param_2 + 0x4c) + 0x12);
    param_2 = iVar1;
    do {
      iVar1 = *(int *)(iVar5 + 0x3c);
      iVar9 = (uint)*puVar11 * 0x20;
      iVar8 = (uint)puVar11[-1] * 0x20;
      fVar2 = *(float *)(iVar9 + iVar1) - *(float *)(iVar8 + iVar1);
      fVar4 = *(float *)(iVar9 + 4 + iVar1) - *(float *)(iVar8 + 4 + iVar1);
      pfVar7 = (float *)(iVar8 + iVar1);
      fVar3 = *(float *)(iVar9 + iVar1 + 8) - pfVar7[2];
      pfVar10 = (float *)((uint)puVar11[1] * 0x20 + iVar1);
      fStack_18 = -((pfVar10[2] - pfVar7[2]) * fVar4 - (pfVar10[1] - pfVar7[1]) * fVar3);
      fStack_14 = -((*pfVar10 - *pfVar7) * fVar3 - fVar2 * (pfVar10[2] - pfVar7[2]));
      fStack_10 = -(fVar2 * (pfVar10[1] - pfVar7[1]) - (*pfVar10 - *pfVar7) * fVar4);
      fVar2 = fStack_18 * fStack_18 + fStack_14 * fStack_14 + fStack_10 * fStack_10;
      if (_DAT_004c7084 < fVar2) {
        fVar15 = (float10)thunk_FUN_00418100(fVar2);
        fStack_18 = (float)(fVar15 * (float10)fStack_18);
        fStack_14 = (float)(fVar15 * (float10)fStack_14);
        fStack_10 = (float)(fVar15 * (float10)fStack_10);
      }
      pfVar7 = (float *)(param_1 + (uint)puVar11[-1] * 4);
      *pfVar7 = fStack_18 + *pfVar7;
      pfVar7[1] = fStack_14 + pfVar7[1];
      pfVar7[2] = fStack_10 + pfVar7[2];
      pfVar7 = (float *)(param_1 + (uint)*puVar11 * 4);
      *pfVar7 = fStack_18 + *pfVar7;
      pfVar7[1] = fStack_14 + pfVar7[1];
      pfVar7[2] = fStack_10 + pfVar7[2];
      pfVar7 = (float *)(param_1 + (uint)puVar11[1] * 4);
      *pfVar7 = fStack_18 + *pfVar7;
      pfVar7[1] = fStack_14 + pfVar7[1];
      pfVar7[2] = fStack_10 + pfVar7[2];
      if ((puVar11[3] & 0x40) != 0) {
        pfVar7 = (float *)(param_1 + (uint)puVar11[2] * 4);
        *pfVar7 = fStack_18 + *pfVar7;
        pfVar7[1] = fStack_14 + pfVar7[1];
        pfVar7[2] = fStack_10 + pfVar7[2];
      }
      puVar11 = puVar11 + 0x10;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  if (0 < (int)uVar14) {
    pfVar7 = (float *)(param_1 + 1);
    do {
      fVar2 = *pfVar7 * *pfVar7 + pfVar7[1] * pfVar7[1] + pfVar7[-1] * pfVar7[-1];
      if (_DAT_004c7084 < fVar2) {
        fVar15 = (float10)thunk_FUN_00418100(fVar2);
        pfVar7[-1] = (float)(fVar15 * (float10)pfVar7[-1]);
        *pfVar7 = (float)(fVar15 * (float10)*pfVar7);
        pfVar7[1] = (float)(fVar15 * (float10)pfVar7[1]);
      }
      uVar14 = uVar14 - 1;
      pfVar7[-1] = pfVar7[-1] * _DAT_004c7f10 + _DAT_004c749c;
      *pfVar7 = *pfVar7 * _DAT_004c7f10 + _DAT_004c749c;
      pfVar7 = pfVar7 + 4;
    } while (uVar14 != 0);
  }
  pbVar12 = *(byte **)(iVar5 + 0x1c8);
  iVar1 = *(int *)(iVar5 + 0x1dc) + -1 + *(int *)(iVar5 + 0x1d0);
  if (-1 < iVar1) {
    param_1 = (undefined4 *)(iVar1 + 1);
    do {
      puVar11 = (ushort *)(pbVar12 + 2);
      pbVar12 = pbVar12 + 4;
      param_2 = (uint)(*puVar11 >> 3);
      if (-1 < (int)(param_2 - 1)) {
        do {
          uVar14 = (uint)*pbVar12;
          pbVar12 = pbVar12 + 2;
          if (-1 < (int)(uVar14 - 1)) {
            do {
              uVar6 = __ftol();
              *(undefined2 *)(pbVar12 + 2) = uVar6;
              uVar6 = __ftol();
              *(undefined2 *)(pbVar12 + 4) = uVar6;
              pbVar12 = pbVar12 + 6;
              uVar14 = uVar14 - 1;
            } while (uVar14 != 0);
          }
          param_2 = param_2 - 1;
        } while (param_2 != 0);
      }
      param_1 = (undefined4 *)((int)param_1 + -1);
    } while (param_1 != (undefined4 *)0x0);
  }
  return;
}


