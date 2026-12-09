/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00485ac0 FUN_00485ac0
 * Signature and identifiers may be inferred. Body: 00485ac0-00485cc1
 * Decompiler message: 
 */

void FUN_00485ac0(uint *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  float fVar8;
  uint *puVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  float *pfVar13;
  int iVar14;
  
  puVar9 = param_1;
  uVar12 = param_1[0x22] + 1;
  param_1[0x22] = uVar12;
  if (0x1e < (int)uVar12) {
    thunk_FUN_004790a0(param_1,1);
    return;
  }
  uVar10 = *param_1;
  param_1 = (uint *)0x0;
  if (uVar10 != 0) {
    uVar10 = (int)uVar12 / 2 & 7;
    iVar14 = 0;
    do {
      pfVar13 = (float *)(iVar14 + puVar9[5]);
      *pfVar13 = pfVar13[3] + *pfVar13;
      pfVar13[1] = pfVar13[4] + pfVar13[1];
      pfVar13[2] = pfVar13[5] + pfVar13[2];
      thunk_FUN_00478eb0(pfVar13 + 3,pfVar13 + 3,pfVar13 + 6);
      pfVar13[0x12] = (float)((int)pfVar13[0x12] + 1);
      puVar1 = (undefined4 *)(iVar14 + puVar9[5]);
      uVar2 = *puVar1;
      uVar3 = puVar1[1];
      uVar4 = puVar1[2];
      iVar5 = puVar1[0x15];
      if (uVar10 == (int)uVar12 / 2) {
        *(undefined4 *)(iVar5 + 0x28) = 0;
        *(undefined4 *)(iVar5 + 0x30) = 0x3f000000;
        *(float *)(iVar5 + 0x24) = (float)((float10)uVar10 * (float10)0.125);
        *(float *)(iVar5 + 0x2c) = (float)((float10)(uVar10 + 1) * (float10)0.125);
      }
      else {
        *(undefined4 *)(iVar5 + 0x28) = 0x3f000000;
        *(undefined4 *)(iVar5 + 0x30) = 0x3f800000;
        *(float *)(iVar5 + 0x24) = (float)((float10)uVar10 * (float10)0.125);
        *(float *)(iVar5 + 0x2c) = (float)((float10)(uVar10 + 1) * (float10)0.125);
      }
      iVar11 = *(int *)(iVar14 + 0x48 + puVar9[5]);
      iVar5 = iVar14 + puVar9[5];
      *(undefined4 *)(iVar5 + 0x44) = 0xffffffff;
      iVar6 = *(int *)(iVar14 + 0x54 + puVar9[5]);
      fVar8 = (float)iVar11 * *(float *)(iVar5 + 0x3c) * 16.0 + 64.0;
      *(float *)(iVar6 + 0x1c) = fVar8;
      *(float *)(iVar6 + 0x20) = fVar8;
      puVar1 = *(undefined4 **)(iVar14 + 0x54 + puVar9[5]);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      iVar5 = *(int *)(iVar14 + 0x54 + puVar9[5]);
      *(undefined2 *)(iVar5 + 0x38) = 0;
      *(undefined2 *)(iVar5 + 0x3a) = 0;
      *(undefined2 *)(iVar5 + 0x3c) = 0;
      *(undefined4 *)(iVar5 + 0xc) = uVar2;
      *(undefined4 *)(iVar5 + 0x10) = uVar3;
      *(undefined4 *)(iVar5 + 0x14) = uVar4;
      *(byte *)(iVar5 + 0x3f) = *(byte *)(iVar5 + 0x3f) | 0x1c;
      uVar7 = *(uint *)(iVar14 + 0x44 + puVar9[5]);
      iVar5 = iVar14 + puVar9[5];
      iVar11 = __ftol();
      iVar14 = iVar14 + 0x60;
      *(uint *)(*(int *)(iVar5 + 0x54) + 0x34) = uVar7 & 0xffffff | iVar11 << 0x18;
      param_1 = (uint *)((int)param_1 + 1);
    } while (param_1 < *puVar9);
  }
  return;
}

