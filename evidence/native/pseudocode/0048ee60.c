// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048ee60

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048ee60(uint *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  float fVar7;
  float fVar8;
  uint *puVar9;
  int iVar10;
  int iVar11;
  
  puVar9 = param_1;
  uVar2 = *param_1;
  param_1[0x22] = param_1[0x22] + 1;
  param_1 = (uint *)0x0;
  if (uVar2 != 0) {
    iVar11 = 0;
    do {
      puVar1 = (undefined4 *)(puVar9[5] + iVar11);
      uVar3 = *puVar1;
      uVar4 = puVar1[1];
      uVar5 = puVar1[2];
      fVar8 = (float)_DAT_004c7070;
      fVar7 = (float)_DAT_004c74a0;
      if ((float)puVar9[0x13] < _DAT_004c7084) {
        puVar9[0x13] = 0x3a83126f;
      }
      iVar10 = puVar1[0x15];
      fVar7 = ((float)puVar9[0x13] + (float)_DAT_004c7070) *
              (_DAT_004c73ac - (fVar8 - (float)puVar9[0x14] / (float)(int)puVar9[0x16]) * fVar7) *
              (float)puVar1[0xf] * (float)_DAT_004c7988;
      *(float *)(iVar10 + 0x1c) = fVar7;
      *(float *)(iVar10 + 0x20) = fVar7;
      puVar1 = *(undefined4 **)(puVar9[5] + 0x54 + iVar11);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      uVar2 = puVar9[0x22];
      iVar10 = *(int *)(puVar9[5] + 0x54 + iVar11);
      *(short *)(iVar10 + 0x3c) = (short)(uVar2 << 0xb);
      *(undefined2 *)(iVar10 + 0x38) = 0;
      *(undefined2 *)(iVar10 + 0x3a) = 0;
      *(undefined4 *)(iVar10 + 0xc) = uVar3;
      *(undefined4 *)(iVar10 + 0x10) = uVar4;
      *(undefined4 *)(iVar10 + 0x14) = uVar5;
      *(byte *)(iVar10 + 0x3f) =
           (uVar2 << 0xb == -0x10000) << 4 | *(byte *)(iVar10 + 0x3f) & 0xef | 0xc;
      uVar2 = puVar9[5];
      uVar6 = *(uint *)(uVar2 + 0x44 + iVar11);
      iVar10 = __ftol();
      *(uint *)(*(int *)(uVar2 + iVar11 + 0x54) + 0x34) = uVar6 & 0xffffff | iVar10 << 0x18;
      *(uint *)(puVar9[5] + 0x48 + iVar11) = puVar9[0x22];
      thunk_FUN_0048ecf0(puVar9[5] + iVar11,puVar9 + 7);
      param_1 = (uint *)((int)param_1 + 1);
      iVar11 = iVar11 + 0x60;
    } while (param_1 < *puVar9);
  }
  uVar2 = puVar9[0x14];
  puVar9[0x14] = uVar2 + 0x1e;
  if (puVar9[0x16] <= uVar2 + 0x1e) {
    thunk_FUN_004790a0(puVar9,1);
  }
  return;
}


