// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047e730

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047e730(uint *param_1)

{
  float fVar1;
  float fVar2;
  undefined4 uVar3;
  float fVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  float fVar8;
  uint *puVar9;
  float *pfVar10;
  undefined4 *puVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  float fVar15;
  
  puVar9 = param_1;
  param_1[0x22] = param_1[0x22] + 1;
  if (param_1[0x26] != 0xffffffff) {
    thunk_FUN_00499f90(param_1[0x26],param_1[5]);
    uVar14 = *(uint *)(param_1[5] + 0x44);
    thunk_FUN_00499f20(param_1[0x26],(float)(uVar14 >> 0x10 & 0xff),(float)(uVar14 >> 8 & 0xff),
                       (float)(uVar14 & 0xff));
    if (*(int *)(param_1[5] + 0x48) < 10) {
      uVar14 = param_1[0x26];
      fVar15 = (float)((float10)param_1[0x15] * (float10)_DAT_004c7470 *
                      (float10)*(int *)(param_1[5] + 0x48));
    }
    else {
      uVar14 = param_1[0x26];
      fVar15 = (float)param_1[0x15];
    }
    thunk_FUN_00499f60(uVar14,fVar15);
  }
  uVar14 = *param_1;
  param_1 = (uint *)0x0;
  if (uVar14 == 0) {
    return;
  }
  iVar13 = 0;
  do {
    pfVar10 = (float *)(iVar13 + puVar9[5]);
    *pfVar10 = *pfVar10 + pfVar10[3];
    pfVar10[1] = pfVar10[4] + pfVar10[1];
    pfVar10[2] = pfVar10[5] + pfVar10[2];
    pfVar10[3] = pfVar10[3] + pfVar10[6];
    pfVar10[4] = pfVar10[4] + pfVar10[7];
    pfVar10[5] = pfVar10[5] + pfVar10[8];
    pfVar10[0x12] = (float)((int)pfVar10[0x12] + 1);
    uVar14 = puVar9[5];
    if (*(float *)(iVar13 + 0x34 + uVar14) <= *(float *)(iVar13 + 4 + uVar14)) {
      if (puVar9[0x19] == 1) {
        thunk_FUN_004790a0(puVar9,1);
        return;
      }
      thunk_FUN_0047e670(iVar13 + uVar14,puVar9 + 7);
    }
    puVar11 = (undefined4 *)(iVar13 + puVar9[5]);
    uVar3 = *puVar11;
    fVar4 = (float)puVar11[1];
    uVar14 = puVar9[0x17];
    uVar5 = puVar11[2];
    uVar6 = puVar9[0x16];
    fVar15 = (float)puVar9[0xe];
    fVar1 = (float)puVar9[0xb];
    fVar2 = (float)puVar9[0xb];
    thunk_FUN_004991f0();
    iVar12 = __ftol();
    iVar7 = *(int *)(iVar13 + 0x54 + puVar9[5]);
    fVar8 = (float)_DAT_004c78e8;
    *(short *)(iVar7 + 0x12) = (short)iVar12;
    *(undefined4 *)(iVar7 + 4) = uVar3;
    *(float *)(iVar7 + 0x20) =
         ((fVar4 - fVar2) * ((float)(uVar14 - uVar6) / (fVar15 - fVar1)) + (float)(int)uVar6) *
         fVar8;
    *(float *)(iVar7 + 8) = fVar4;
    *(undefined2 *)(iVar7 + 0x10) = 0;
    *(undefined4 *)(iVar7 + 0xc) = uVar5;
    *(undefined2 *)(iVar7 + 0x14) = 0;
    *(byte *)(iVar7 + 0x6d) = (iVar12 == -0x10000) << 4 | *(byte *)(iVar7 + 0x6d) & 0x87;
    iVar7 = iVar13 + puVar9[5];
    iVar12 = __ftol();
    iVar13 = iVar13 + 0x60;
    *(uint *)(*(int *)(iVar7 + 0x54) + 0x18) =
         (iVar12 + 1) * -0x1000000 | *(uint *)(iVar7 + 0x44) & 0xffffff;
    param_1 = (uint *)((int)param_1 + 1);
  } while (param_1 < *puVar9);
  return;
}


