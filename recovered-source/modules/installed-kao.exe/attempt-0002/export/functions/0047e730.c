/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0047e730 FUN_0047e730
 * Signature and identifiers may be inferred. Body: 0047e730-0047e9a8
 * Decompiler message: 
 */

void FUN_0047e730(uint *param_1)

{
  float fVar1;
  float fVar2;
  undefined4 uVar3;
  float fVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  uint *puVar8;
  float *pfVar9;
  undefined4 *puVar10;
  int iVar11;
  int iVar12;
  uint uVar13;
  float fVar14;
  
  puVar8 = param_1;
  param_1[0x22] = param_1[0x22] + 1;
  if (param_1[0x26] != 0xffffffff) {
    thunk_FUN_00499f90(param_1[0x26],param_1[5]);
    uVar13 = *(uint *)(param_1[5] + 0x44);
    thunk_FUN_00499f20(param_1[0x26],(float)(uVar13 >> 0x10 & 0xff),(float)(uVar13 >> 8 & 0xff),
                       (float)(uVar13 & 0xff));
    if (*(int *)(param_1[5] + 0x48) < 10) {
      uVar13 = param_1[0x26];
      fVar14 = (float)((float10)param_1[0x15] * (float10)0.1 * (float10)*(int *)(param_1[5] + 0x48))
      ;
    }
    else {
      uVar13 = param_1[0x26];
      fVar14 = (float)param_1[0x15];
    }
    thunk_FUN_00499f60(uVar13,fVar14);
  }
  uVar13 = *param_1;
  param_1 = (uint *)0x0;
  if (uVar13 == 0) {
    return;
  }
  iVar12 = 0;
  do {
    pfVar9 = (float *)(iVar12 + puVar8[5]);
    *pfVar9 = *pfVar9 + pfVar9[3];
    pfVar9[1] = pfVar9[4] + pfVar9[1];
    pfVar9[2] = pfVar9[5] + pfVar9[2];
    pfVar9[3] = pfVar9[3] + pfVar9[6];
    pfVar9[4] = pfVar9[4] + pfVar9[7];
    pfVar9[5] = pfVar9[5] + pfVar9[8];
    pfVar9[0x12] = (float)((int)pfVar9[0x12] + 1);
    uVar13 = puVar8[5];
    if (*(float *)(iVar12 + 0x34 + uVar13) <= *(float *)(iVar12 + 4 + uVar13)) {
      if (puVar8[0x19] == 1) {
        thunk_FUN_004790a0(puVar8,1);
        return;
      }
      thunk_FUN_0047e670(iVar12 + uVar13,puVar8 + 7);
    }
    puVar10 = (undefined4 *)(iVar12 + puVar8[5]);
    uVar3 = *puVar10;
    fVar4 = (float)puVar10[1];
    uVar13 = puVar8[0x17];
    uVar5 = puVar10[2];
    uVar6 = puVar8[0x16];
    fVar14 = (float)puVar8[0xe];
    fVar1 = (float)puVar8[0xb];
    fVar2 = (float)puVar8[0xb];
    thunk_FUN_004991f0();
    iVar11 = __ftol();
    iVar7 = *(int *)(iVar12 + 0x54 + puVar8[5]);
    *(short *)(iVar7 + 0x12) = (short)iVar11;
    *(undefined4 *)(iVar7 + 4) = uVar3;
    *(float *)(iVar7 + 0x20) =
         ((fVar4 - fVar2) * ((float)(uVar13 - uVar6) / (fVar14 - fVar1)) + (float)(int)uVar6) *
         0.0078125;
    *(float *)(iVar7 + 8) = fVar4;
    *(undefined2 *)(iVar7 + 0x10) = 0;
    *(undefined4 *)(iVar7 + 0xc) = uVar5;
    *(undefined2 *)(iVar7 + 0x14) = 0;
    *(byte *)(iVar7 + 0x6d) = (iVar11 == -0x10000) << 4 | *(byte *)(iVar7 + 0x6d) & 0x87;
    iVar7 = iVar12 + puVar8[5];
    iVar11 = __ftol();
    iVar12 = iVar12 + 0x60;
    *(uint *)(*(int *)(iVar7 + 0x54) + 0x18) =
         (iVar11 + 1) * -0x1000000 | *(uint *)(iVar7 + 0x44) & 0xffffff;
    param_1 = (uint *)((int)param_1 + 1);
  } while (param_1 < *puVar8);
  return;
}

