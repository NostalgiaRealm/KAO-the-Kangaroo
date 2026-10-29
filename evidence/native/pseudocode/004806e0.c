// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004806e0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004806e0(uint *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  float fVar8;
  int iVar9;
  int iVar10;
  float *pfVar11;
  int iVar12;
  uint local_10;
  
  param_1[0x22] = param_1[0x22] + 1;
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    thunk_FUN_004805b0(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  param_1[0x25] = param_1[0x25] + 1;
  local_10 = 0;
  if (*param_1 != 0) {
    do {
      if (local_10 == 0) {
        uVar2 = param_1[7];
        uVar6 = param_1[8];
        uVar7 = param_1[9];
        iVar12 = *(int *)(param_1[5] + 0x54);
        *(undefined4 *)(iVar12 + 0x1c) = 0x43000000;
        *(undefined4 *)(iVar12 + 0x20) = 0x43000000;
        puVar1 = *(undefined4 **)(param_1[5] + 0x54);
        *puVar1 = 0;
        puVar1[1] = 0;
        puVar1[2] = 0;
        thunk_FUN_004991f0();
        iVar10 = __ftol();
        iVar12 = *(int *)(param_1[5] + 0x54);
        *(short *)(iVar12 + 0x3c) = (short)iVar10;
        *(uint *)(iVar12 + 0xc) = uVar2;
        *(uint *)(iVar12 + 0x10) = uVar6;
        *(undefined2 *)(iVar12 + 0x38) = 0;
        *(undefined2 *)(iVar12 + 0x3a) = 0;
        *(uint *)(iVar12 + 0x14) = uVar7;
        *(byte *)(iVar12 + 0x3f) = (iVar10 == -0x10000) << 4 | *(byte *)(iVar12 + 0x3f) & 0xef | 0xc
        ;
        *(undefined4 *)(*(int *)(param_1[5] + 0x54) + 0x34) = 0xa0ffffff;
      }
      else {
        iVar12 = local_10 * 0x60;
        pfVar11 = (float *)(param_1[5] + iVar12);
        *pfVar11 = pfVar11[3] + *pfVar11;
        pfVar11[1] = pfVar11[4] + pfVar11[1];
        pfVar11[2] = pfVar11[5] + pfVar11[2];
        thunk_FUN_00478eb0(pfVar11 + 3,pfVar11 + 3,pfVar11 + 6);
        pfVar11[0x12] = (float)((int)pfVar11[0x12] + 1);
        uVar2 = param_1[5];
        if (*(int *)(uVar2 + 0x4c + iVar12) < *(int *)(uVar2 + 0x48 + iVar12)) {
          thunk_FUN_004805b0(uVar2 + iVar12,param_1 + 7);
        }
        puVar1 = (undefined4 *)(param_1[5] + iVar12);
        uVar3 = *puVar1;
        uVar4 = puVar1[1];
        uVar5 = puVar1[2];
        iVar10 = puVar1[0x15];
        fVar8 = (float)puVar1[0xf] * _DAT_004c74f4 * _DAT_004c7a84;
        *(float *)(iVar10 + 0x1c) = fVar8;
        *(float *)(iVar10 + 0x20) = fVar8;
        puVar1 = *(undefined4 **)(param_1[5] + 0x54 + iVar12);
        *puVar1 = 0;
        puVar1[1] = 0;
        puVar1[2] = 0;
        thunk_FUN_004991f0();
        iVar9 = __ftol();
        iVar10 = *(int *)(param_1[5] + 0x54 + iVar12);
        *(short *)(iVar10 + 0x3c) = (short)iVar9;
        *(undefined4 *)(iVar10 + 0xc) = uVar3;
        *(undefined2 *)(iVar10 + 0x38) = 0;
        *(undefined4 *)(iVar10 + 0x10) = uVar4;
        *(undefined4 *)(iVar10 + 0x14) = uVar5;
        *(undefined2 *)(iVar10 + 0x3a) = 0;
        *(byte *)(iVar10 + 0x3f) = (iVar9 == -0x10000) << 4 | *(byte *)(iVar10 + 0x3f) & 0xef | 0xc;
        uVar2 = param_1[5];
        uVar6 = *(uint *)(iVar12 + uVar2 + 0x44);
        iVar10 = __ftol();
        *(uint *)(*(int *)(iVar12 + uVar2 + 0x54) + 0x34) = uVar6 & 0xffffff | iVar10 << 0x18;
      }
      local_10 = local_10 + 1;
    } while (local_10 < *param_1);
  }
  return;
}


