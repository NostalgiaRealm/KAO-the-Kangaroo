// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00480d30

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00480d30(uint *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  float fVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  float *pfVar10;
  uint local_30;
  uint local_2c;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  undefined4 uStack_4;
  
  puVar7 = param_1;
  param_1[0x22] = param_1[0x22] + 1;
  if (param_1[0x26] != 0xffffffff) {
    thunk_FUN_00499f90(param_1[0x26],param_1 + 7);
    uVar2 = *(uint *)(param_1[5] + 0x44);
    param_1._2_1_ = (byte)(uVar2 >> 0x10);
    thunk_FUN_00499f20(puVar7[0x26],(float)((ulonglong)param_1._2_1_ << 1),
                       (float)((uVar2 >> 8 & 0xff) << 1),(float)((uVar2 & 0xff) << 1));
    thunk_FUN_00499f60(puVar7[0x26],0x43c10000);
  }
  if (((int)*puVar7 < (int)puVar7[1]) && ((int)puVar7[0x24] <= (int)puVar7[0x25])) {
    (*(code *)puVar7[3])(*puVar7 * 0x60 + puVar7[5],puVar7 + 7);
    puVar7[0x25] = 0;
    *puVar7 = *puVar7 + 1;
  }
  puVar7[0x25] = puVar7[0x25] + 1;
  local_30 = 0;
  local_2c = 0;
  if (*puVar7 != 0) {
    iVar9 = 0;
    do {
      pfVar10 = (float *)(iVar9 + puVar7[5]);
      *pfVar10 = pfVar10[3] + *pfVar10;
      pfVar10[1] = pfVar10[4] + pfVar10[1];
      pfVar10[2] = pfVar10[5] + pfVar10[2];
      thunk_FUN_00478eb0(pfVar10 + 3,pfVar10 + 3,pfVar10 + 6);
      pfVar10[0x12] = (float)((int)pfVar10[0x12] + 1);
      uVar2 = puVar7[5];
      if ((*(int *)(uVar2 + 0x4c + iVar9) < *(int *)(uVar2 + 0x48 + iVar9)) && (puVar7[0x37] == 0))
      {
        (*(code *)puVar7[3])(uVar2 + iVar9,puVar7 + 7);
      }
      puVar1 = (undefined4 *)(puVar7[5] + iVar9);
      uVar3 = *puVar1;
      uVar4 = puVar1[1];
      uStack_4 = puVar1[2];
      iVar5 = puVar1[0x12];
      if (((float)_DAT_004c7070 - (float)iVar5 / (float)(int)puVar1[0x13]) * (float)_DAT_004c74a0 <
          _DAT_004c7084) {
        local_30 = local_30 + 1;
      }
      if (puVar7[0x15] == 2) {
        iVar8 = puVar1[0x15];
        fVar6 = (float)iVar5 * (float)_DAT_004c7740 + (float)puVar1[0xf];
        *(short *)(iVar8 + 0x3c) = (short)(iVar5 << 6);
        *(undefined4 *)(iVar8 + 0xc) = uVar3;
        *(undefined4 *)(iVar8 + 0x10) = uVar4;
        *(undefined4 *)(iVar8 + 0x14) = uStack_4;
        *(undefined2 *)(iVar8 + 0x38) = 0;
        *(undefined2 *)(iVar8 + 0x3a) = 0;
        *(byte *)(iVar8 + 0x3f) =
             (iVar5 << 6 == -0x10000) << 4 | *(byte *)(iVar8 + 0x3f) & 0xef | 0xc;
      }
      else {
        fVar6 = (float)iVar5 * (float)_DAT_004c7108 + (float)puVar1[0xf] * _DAT_004c74f8;
        thunk_FUN_004991f0();
        iVar8 = __ftol();
        iVar5 = *(int *)(puVar7[5] + 0x54 + iVar9);
        *(short *)(iVar5 + 0x3c) = (short)iVar8;
        *(undefined4 *)(iVar5 + 0xc) = uVar3;
        *(undefined4 *)(iVar5 + 0x10) = uVar4;
        *(undefined4 *)(iVar5 + 0x14) = uStack_4;
        *(undefined2 *)(iVar5 + 0x38) = 0;
        *(undefined2 *)(iVar5 + 0x3a) = 0;
        *(byte *)(iVar5 + 0x3f) = (iVar8 == -0x10000) << 4 | *(byte *)(iVar5 + 0x3f) & 0xef | 0xc;
      }
      iVar5 = *(int *)(puVar7[5] + 0x54 + iVar9);
      *(float *)(iVar5 + 0x1c) = fVar6;
      *(float *)(iVar5 + 0x20) = fVar6;
      puVar1 = *(undefined4 **)(puVar7[5] + 0x54 + iVar9);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      uVar2 = *(uint *)(puVar7[5] + 0x44 + iVar9);
      iVar5 = puVar7[5] + iVar9;
      iVar8 = __ftol();
      iVar9 = iVar9 + 0x60;
      *(uint *)(*(int *)(iVar5 + 0x54) + 0x34) = uVar2 & 0xffffff | iVar8 << 0x18;
      local_2c = local_2c + 1;
    } while (local_2c < *puVar7);
  }
  fStack_24 = (float)puVar7[7] + _DAT_004c74f0;
  fStack_20 = (float)puVar7[8] + _DAT_004c74f0;
  fStack_1c = (float)puVar7[9] + _DAT_004c74f0;
  fStack_18 = (float)puVar7[7] - _DAT_004c74f0;
  fStack_14 = (float)puVar7[8] - _DAT_004c74f0;
  fStack_10 = (float)puVar7[9] - _DAT_004c74f0;
  thunk_FUN_00496c30(puVar7[0x1a],&fStack_18,&fStack_24);
  if ((puVar7[0x37] != 0) && (local_30 == *puVar7)) {
    puVar7[0x36] = 0;
    thunk_FUN_004790a0(puVar7,1);
  }
  return;
}


