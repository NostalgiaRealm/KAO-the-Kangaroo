// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047b1c0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047b1c0(uint *param_1)

{
  uint uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  undefined4 *puVar6;
  int iVar7;
  float fVar8;
  uint *puVar9;
  ushort uVar10;
  float *pfVar11;
  int iVar12;
  int iVar13;
  float10 fVar14;
  float10 fVar15;
  float10 fVar16;
  
  puVar9 = param_1;
  uVar1 = param_1[0x22];
  param_1[0x22] = uVar1 + 1;
  if ((int)(uVar1 + 1) < (int)param_1[0x21]) {
    if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
      thunk_FUN_0047b040(*param_1 * 0x60 + param_1[5],param_1 + 7);
      param_1[0x25] = 0;
      *param_1 = *param_1 + 1;
    }
    uVar1 = *param_1;
    param_1[0x25] = param_1[0x25] + 1;
    param_1 = (uint *)0x0;
    if (uVar1 != 0) {
      do {
        iVar13 = (int)param_1 * 0x60;
        pfVar11 = (float *)(puVar9[5] + iVar13);
        *pfVar11 = *pfVar11 + pfVar11[3];
        pfVar11[1] = pfVar11[4] + pfVar11[1];
        pfVar11[2] = pfVar11[5] + pfVar11[2];
        pfVar11[3] = pfVar11[3] + pfVar11[6];
        pfVar11[4] = pfVar11[4] + pfVar11[7];
        pfVar11[5] = pfVar11[5] + pfVar11[8];
        pfVar11[0x12] = (float)((int)pfVar11[0x12] + 1);
        pfVar11 = (float *)(puVar9[5] + iVar13);
        fVar2 = *pfVar11;
        iVar7 = (int)pfVar11[0x12] * 2;
        fVar3 = pfVar11[1];
        fVar14 = (float10)(int)pfVar11[0x12] * (float10)_DAT_004c7938;
        fVar15 = (float10)iVar7;
        fVar4 = pfVar11[2];
        fVar16 = (float10)fcos(fVar14);
        fVar14 = (float10)fsin(fVar14);
        iVar12 = __ftol();
        if (iVar12 < 0) {
          iVar12 = 0;
        }
        fVar8 = (float)iVar7;
        fVar5 = pfVar11[0x15];
        *(float *)((int)fVar5 + 0x1c) = fVar8;
        *(float *)((int)fVar5 + 0x20) = fVar8;
        puVar6 = *(undefined4 **)(puVar9[5] + 0x54 + iVar13);
        *puVar6 = 0;
        puVar6[1] = 0;
        puVar6[2] = 0;
        *(uint *)(*(int *)(puVar9[5] + iVar13 + 0x54) + 0x34) =
             *(uint *)(puVar9[5] + 0x44 + iVar13) & 0xffffff | iVar12 << 0x18;
        thunk_FUN_004991f0();
        uVar10 = __ftol();
        iVar7 = *(int *)(puVar9[5] + 0x54 + iVar13);
        *(ushort *)(iVar7 + 0x3c) = uVar10;
        *(float *)(iVar7 + 0xc) = (float)(fVar16 * fVar15 + (float10)fVar2);
        *(undefined2 *)(iVar7 + 0x38) = 0;
        *(float *)(iVar7 + 0x10) = fVar3;
        *(float *)(iVar7 + 0x14) = (float)(fVar14 * fVar15 + (float10)fVar4);
        *(undefined2 *)(iVar7 + 0x3a) = 0;
        *(byte *)(iVar7 + 0x3f) = (uVar10 == 0xffff0000) << 4 | *(byte *)(iVar7 + 0x3f) & 0xef | 0xc
        ;
        if (param_1 == (uint *)0x0) {
          thunk_FUN_00499f90(puVar9[0x26],puVar9[5]);
          uVar1 = *(uint *)(puVar9[5] + 0x44);
          thunk_FUN_00499f20(puVar9[0x26],(float)(uVar1 >> 0x10 & 0xff),(float)(uVar1 >> 8 & 0xff),
                             (float)(uVar1 & 0xff));
          thunk_FUN_00499f60(puVar9[0x26],0x43000000);
        }
        param_1 = (uint *)((int)param_1 + 1);
      } while (param_1 < *puVar9);
    }
    return;
  }
  thunk_FUN_004790a0(param_1,1);
  return;
}


