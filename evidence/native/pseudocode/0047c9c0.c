// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047c9c0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047c9c0(uint *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  float fVar7;
  uint *puVar8;
  float *pfVar9;
  int iVar10;
  int iVar11;
  
  puVar8 = param_1;
  uVar2 = param_1[0x22];
  param_1[0x22] = uVar2 + 1;
  if ((int)(uVar2 + 1) < (int)param_1[0x21]) {
    uVar2 = *param_1;
    param_1 = (uint *)0x0;
    if (uVar2 != 0) {
      iVar11 = 0;
      do {
        pfVar9 = (float *)(iVar11 + puVar8[5]);
        *pfVar9 = pfVar9[3] + *pfVar9;
        pfVar9[1] = pfVar9[4] + pfVar9[1];
        pfVar9[2] = pfVar9[5] + pfVar9[2];
        pfVar9[3] = pfVar9[3] + pfVar9[6];
        pfVar9[4] = pfVar9[4] + pfVar9[7];
        pfVar9[5] = pfVar9[5] + pfVar9[8];
        pfVar9[0x12] = (float)((int)pfVar9[0x12] + 1);
        puVar1 = (undefined4 *)(iVar11 + puVar8[5]);
        uVar3 = *puVar1;
        uVar4 = puVar1[1];
        uVar5 = puVar1[2];
        fVar7 = ((float)_DAT_004c7070 -
                (float)*(int *)(iVar11 + 0x48 + puVar8[5]) / (float)(int)puVar8[0x21]) *
                (float)_DAT_004c74a0;
        if (fVar7 < _DAT_004c7084) {
          fVar7 = _DAT_004c7084;
        }
        iVar6 = puVar1[0x15];
        fVar7 = fVar7 * (float)_DAT_004c7988 * (float)puVar1[0xf] * (float)_DAT_004c74e0;
        *(float *)(iVar6 + 0x1c) = fVar7;
        *(float *)(iVar6 + 0x20) = fVar7;
        puVar1 = *(undefined4 **)(iVar11 + 0x54 + puVar8[5]);
        *puVar1 = 0;
        puVar1[1] = 0;
        puVar1[2] = 0;
        iVar6 = *(int *)(iVar11 + 0x54 + puVar8[5]);
        *(undefined2 *)(iVar6 + 0x38) = 0;
        *(undefined2 *)(iVar6 + 0x3a) = 0;
        *(undefined2 *)(iVar6 + 0x3c) = 0;
        *(undefined4 *)(iVar6 + 0xc) = uVar3;
        *(undefined4 *)(iVar6 + 0x10) = uVar4;
        *(undefined4 *)(iVar6 + 0x14) = uVar5;
        *(byte *)(iVar6 + 0x3f) = *(byte *)(iVar6 + 0x3f) | 0x1c;
        uVar2 = *(uint *)(iVar11 + 0x44 + puVar8[5]);
        iVar6 = iVar11 + puVar8[5];
        iVar10 = __ftol();
        iVar11 = iVar11 + 0x60;
        *(uint *)(*(int *)(iVar6 + 0x54) + 0x34) = uVar2 & 0xffffff | iVar10 << 0x18;
        param_1 = (uint *)((int)param_1 + 1);
      } while (param_1 < *puVar8);
    }
    return;
  }
  thunk_FUN_004790a0(param_1,1);
  return;
}


