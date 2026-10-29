// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402b08

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00414fb0(uint *param_1)

{
  float *pfVar1;
  uint uVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  undefined4 *puVar10;
  int iVar11;
  uint uVar12;
  float *pfVar13;
  ushort *puVar14;
  uint uVar15;
  float *pfVar16;
  undefined4 *puVar17;
  float *pfVar18;
  uint uStack_30;
  float fStack_20;
  float fStack_1c;
  
  uVar15 = *param_1;
  uStack_30 = param_1[1];
  if (uVar15 != 0) {
    puVar10 = (undefined4 *)param_1[8];
    if (puVar10 == (undefined4 *)0x0) {
      puVar10 = (undefined4 *)
                thunk_FUN_0049a380(uVar15 << 4,0x9df,s_C__Tate_Tatuator_denis_asrc_anim_004ce158);
      param_1[8] = (uint)puVar10;
    }
    puVar17 = puVar10;
    for (iVar11 = (uVar15 & 0xfffffff) << 2; iVar11 != 0; iVar11 = iVar11 + -1) {
      *puVar17 = 0;
      puVar17 = puVar17 + 1;
    }
    for (iVar11 = 0; iVar11 != 0; iVar11 = iVar11 + -1) {
      *(undefined1 *)puVar17 = 0;
      puVar17 = (undefined4 *)((int)puVar17 + 1);
    }
    puVar14 = (ushort *)param_1[7];
    if (0 < (int)uStack_30) {
      do {
        uVar2 = param_1[4];
        uVar12 = (uint)*puVar14;
        pfVar16 = (float *)((uint)puVar14[2] * 0x10 + uVar2);
        iVar11 = uVar12 * 0x10;
        fVar3 = *pfVar16 - *(float *)(uVar2 + iVar11);
        pfVar13 = (float *)(uVar2 + 4 + iVar11);
        fVar4 = pfVar16[1] - *pfVar13;
        pfVar1 = (float *)(uVar2 + 8 + iVar11);
        pfVar18 = (float *)((uint)puVar14[4] * 0x10 + uVar2);
        fVar5 = pfVar16[2] - *pfVar1;
        fVar6 = *pfVar18 - *(float *)(uVar2 + iVar11);
        fVar7 = pfVar18[1] - *pfVar13;
        fVar8 = pfVar18[2] - *pfVar1;
        fVar9 = -(fVar8 * fVar4 - fVar7 * fVar5);
        fStack_20 = -(fVar6 * fVar5 - fVar3 * fVar8);
        fStack_1c = -(fVar3 * fVar7 - fVar6 * fVar4);
        fVar3 = SQRT(fVar9 * fVar9 + fStack_20 * fStack_20 + fStack_1c * fStack_1c);
        if (_DAT_004c7084 < fVar3) {
          fVar3 = _DAT_004c707c / fVar3;
          fVar9 = fVar3 * fVar9;
          fStack_20 = fVar3 * fStack_20;
          fStack_1c = fVar3 * fStack_1c;
        }
        puVar10[uVar12 * 4] = fVar9 + (float)puVar10[uVar12 * 4];
        puVar10[uVar12 * 4 + 1] = fStack_20 + (float)puVar10[uVar12 * 4 + 1];
        puVar10[uVar12 * 4 + 2] = fStack_1c + (float)puVar10[uVar12 * 4 + 2];
        pfVar13 = (float *)(puVar10 + (uint)puVar14[2] * 4);
        *pfVar13 = fVar9 + *pfVar13;
        pfVar13[1] = fStack_20 + pfVar13[1];
        pfVar13[2] = fStack_1c + pfVar13[2];
        pfVar13 = (float *)(puVar10 + (uint)puVar14[4] * 4);
        *pfVar13 = fVar9 + *pfVar13;
        pfVar13[1] = fStack_20 + pfVar13[1];
        pfVar13[2] = fStack_1c + pfVar13[2];
        uStack_30 = uStack_30 - 1;
        puVar14 = puVar14 + 8;
      } while (uStack_30 != 0);
    }
    if (0 < (int)uVar15) {
      pfVar13 = (float *)(puVar10 + 2);
      do {
        fVar3 = SQRT(pfVar13[-1] * pfVar13[-1] + pfVar13[-2] * pfVar13[-2] + *pfVar13 * *pfVar13);
        if (_DAT_004c7084 < fVar3) {
          fVar3 = _DAT_004c707c / fVar3;
          pfVar13[-2] = fVar3 * pfVar13[-2];
          pfVar13[-1] = fVar3 * pfVar13[-1];
          *pfVar13 = fVar3 * *pfVar13;
        }
        pfVar13 = pfVar13 + 4;
        uVar15 = uVar15 - 1;
      } while (uVar15 != 0);
    }
  }
  return;
}


