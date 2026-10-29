/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402130 thunk_FUN_004152a0
 * Signature and identifiers may be inferred. Body: 00402130-00402134
 * Decompiler message: 
 */

void thunk_FUN_004152a0(uint *param_1)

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
  uint uStack_2c;
  float fStack_20;
  float fStack_1c;
  
  uVar11 = *param_1;
  uStack_2c = param_1[1];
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
  if (0 < (int)uStack_2c) {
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
      fStack_20 = -((*pfVar10 - *pfVar7) * fVar5 - fVar3 * (pfVar10[2] - pfVar7[2]));
      fStack_1c = -(fVar3 * (pfVar10[1] - pfVar7[1]) - (*pfVar10 - *pfVar7) * fVar4);
      fVar3 = SQRT(fVar6 * fVar6 + fStack_20 * fStack_20 + fStack_1c * fStack_1c);
      if (0.0 < fVar3) {
        fVar3 = 1.0 / fVar3;
        fVar6 = fVar3 * fVar6;
        fStack_20 = fVar3 * fStack_20;
        fStack_1c = fVar3 * fStack_1c;
      }
      pfVar7 = (float *)(puVar1 + (uint)*puVar13 * 4);
      *pfVar7 = fVar6 + *pfVar7;
      pfVar7[1] = fStack_20 + pfVar7[1];
      pfVar7[2] = fStack_1c + pfVar7[2];
      pfVar7 = (float *)(puVar1 + (uint)puVar13[2] * 4);
      *pfVar7 = fVar6 + *pfVar7;
      pfVar7[1] = fStack_20 + pfVar7[1];
      pfVar7[2] = fStack_1c + pfVar7[2];
      pfVar7 = (float *)(puVar1 + (uint)puVar13[4] * 4);
      *pfVar7 = fVar6 + *pfVar7;
      pfVar7[1] = fStack_20 + pfVar7[1];
      pfVar7[2] = fStack_1c + pfVar7[2];
      uStack_2c = uStack_2c - 1;
      puVar13 = puVar13 + 8;
    } while (uStack_2c != 0);
  }
  if (0 < (int)uVar11) {
    pfVar7 = (float *)(puVar1 + 2);
    do {
      fVar3 = SQRT(*pfVar7 * *pfVar7 + pfVar7[-1] * pfVar7[-1] + pfVar7[-2] * pfVar7[-2]);
      if (0.0 < fVar3) {
        fVar3 = 1.0 / fVar3;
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

