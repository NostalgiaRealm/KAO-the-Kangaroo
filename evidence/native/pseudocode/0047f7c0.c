// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047f7c0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047f7c0(uint *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  float fVar6;
  uint *puVar7;
  float *pfVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  float10 fVar12;
  uint local_c;
  float local_8;
  uint local_4;
  
  puVar7 = param_1;
  local_c = param_1[10];
  local_4 = param_1[0xc];
  local_8 = (float)param_1[0xb] + _DAT_004c7134;
  if (param_1[0x26] != 0xffffffff) {
    thunk_FUN_00499f90(param_1[0x26],&local_c);
    uVar2 = *(uint *)(param_1[5] + 0x44);
    param_1._2_1_ = (byte)(uVar2 >> 0x10);
    thunk_FUN_00499f20(puVar7[0x26],(float)((ulonglong)param_1._2_1_ << 1),
                       (float)((uVar2 >> 8 & 0xff) << 1),(float)((uVar2 & 0xff) << 1));
    fVar12 = (float10)fcos(((float10)_DAT_004c7a68 / (float10)puVar7[0x17]) *
                           (float10)(int)puVar7[0x22]);
    thunk_FUN_00499f60(puVar7[0x26],
                       (float)((float10)puVar7[0x16] *
                              (fVar12 * (float10)_DAT_004c7108 + (float10)_DAT_004c7070)));
  }
  if (((int)*puVar7 < (int)puVar7[1]) && ((int)puVar7[0x24] < (int)puVar7[0x25])) {
    thunk_FUN_0047f660(*puVar7 * 0x60 + puVar7[5],puVar7 + 7);
    puVar7[0x25] = 0;
    *puVar7 = *puVar7 + 1;
  }
  puVar7[0x25] = puVar7[0x25] + 1;
  puVar7[0x22] = puVar7[0x22] + 1;
  param_1 = (uint *)0x0;
  if (*puVar7 != 0) {
    iVar11 = 0;
    do {
      pfVar8 = (float *)(puVar7[5] + iVar11);
      *pfVar8 = pfVar8[3] + *pfVar8;
      pfVar8[1] = pfVar8[4] + pfVar8[1];
      pfVar8[2] = pfVar8[5] + pfVar8[2];
      pfVar8[3] = pfVar8[3] + pfVar8[6];
      pfVar8[4] = pfVar8[4] + pfVar8[7];
      pfVar8[5] = pfVar8[5] + pfVar8[8];
      pfVar8[0x12] = (float)((int)pfVar8[0x12] + 1);
      iVar9 = puVar7[5] + iVar11;
      if (*(int *)(iVar9 + 0x4c) < *(int *)(iVar9 + 0x48)) {
        thunk_FUN_0047f660(iVar9,puVar7 + 7);
      }
      puVar1 = (undefined4 *)(puVar7[5] + iVar11);
      uVar3 = *puVar1;
      uVar4 = puVar1[1];
      uVar5 = puVar1[2];
      fVar6 = (float)puVar1[0xf] * _DAT_004c7a64;
      iVar9 = puVar1[0x15];
      *(float *)(iVar9 + 0x1c) = fVar6;
      *(float *)(iVar9 + 0x20) = fVar6;
      puVar1 = *(undefined4 **)(puVar7[5] + 0x54 + iVar11);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      iVar9 = *(int *)(puVar7[5] + 0x54 + iVar11);
      *(undefined2 *)(iVar9 + 0x38) = 0;
      *(undefined2 *)(iVar9 + 0x3a) = 0;
      *(undefined2 *)(iVar9 + 0x3c) = 0;
      *(undefined4 *)(iVar9 + 0xc) = uVar3;
      *(undefined4 *)(iVar9 + 0x10) = uVar4;
      *(undefined4 *)(iVar9 + 0x14) = uVar5;
      *(byte *)(iVar9 + 0x3f) = *(byte *)(iVar9 + 0x3f) | 0x1c;
      uVar2 = *(uint *)(puVar7[5] + 0x44 + iVar11);
      iVar9 = puVar7[5] + iVar11;
      iVar10 = __ftol();
      iVar11 = iVar11 + 0x60;
      *(uint *)(*(int *)(iVar9 + 0x54) + 0x34) = uVar2 & 0xffffff | iVar10 << 0x18;
      param_1 = (uint *)((int)param_1 + 1);
    } while (param_1 < *puVar7);
  }
  return;
}


