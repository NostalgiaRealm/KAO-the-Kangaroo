// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047ecf0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047ecf0(uint *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  float fVar5;
  uint *puVar6;
  float *pfVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  
  puVar6 = param_1;
  if ((int)param_1[0x22] < (int)param_1[0x21]) {
    if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
      thunk_FUN_0047ec10(*param_1 * 0x60 + param_1[5],param_1 + 7);
      param_1[0x25] = 0;
      *param_1 = *param_1 + 1;
    }
    uVar9 = *param_1;
    iVar10 = 0;
    param_1[0x25] = param_1[0x25] + 1;
    param_1[0x22] = param_1[0x22] + 1;
    param_1 = (uint *)0x0;
    if (uVar9 != 0) {
      do {
        pfVar7 = (float *)(puVar6[5] + iVar10);
        *pfVar7 = pfVar7[3] + *pfVar7;
        pfVar7[1] = pfVar7[4] + pfVar7[1];
        pfVar7[2] = pfVar7[5] + pfVar7[2];
        pfVar7[3] = pfVar7[3] + pfVar7[6];
        pfVar7[4] = pfVar7[4] + pfVar7[7];
        pfVar7[5] = pfVar7[5] + pfVar7[8];
        pfVar7[0x12] = (float)((int)pfVar7[0x12] + 1);
        uVar9 = puVar6[5];
        if (*(int *)(uVar9 + 0x4c + iVar10) <= *(int *)(uVar9 + 0x48 + iVar10)) {
          thunk_FUN_0047ec10(uVar9 + iVar10,puVar6 + 7);
        }
        puVar1 = (undefined4 *)(puVar6[5] + iVar10);
        uVar2 = *puVar1;
        uVar3 = puVar1[1];
        uVar4 = puVar1[2];
        iVar8 = puVar1[0x15];
        fVar5 = (float)puVar1[0xf] + (float)puVar1[0xf] + _DAT_004c74f4;
        *(float *)(iVar8 + 0x1c) = fVar5;
        *(float *)(iVar8 + 0x20) = fVar5;
        puVar1 = *(undefined4 **)(puVar6[5] + 0x54 + iVar10);
        *puVar1 = 0;
        puVar1[1] = 0;
        puVar1[2] = 0;
        iVar8 = __ftol();
        *(uint *)(*(int *)(puVar6[5] + 0x54 + iVar10) + 0x34) = iVar8 << 0x18 | 0xc8c8c8;
        iVar8 = *(int *)(puVar6[5] + iVar10 + 0x54);
        uVar9 = *(uint *)(puVar6[5] + iVar10 + 0x48) & 0x1ff;
        *(undefined4 *)(iVar8 + 0xc) = uVar2;
        *(short *)(iVar8 + 0x3c) = (short)uVar9 * 0x80;
        *(undefined4 *)(iVar8 + 0x10) = uVar3;
        *(undefined4 *)(iVar8 + 0x14) = uVar4;
        *(undefined2 *)(iVar8 + 0x38) = 0;
        *(undefined2 *)(iVar8 + 0x3a) = 0;
        iVar10 = iVar10 + 0x60;
        *(byte *)(iVar8 + 0x3f) = (uVar9 == 0x1fffe00) << 4 | *(byte *)(iVar8 + 0x3f) & 0xef | 0xc;
        param_1 = (uint *)((int)param_1 + 1);
      } while (param_1 < *puVar6);
    }
    return;
  }
  thunk_FUN_004790a0(param_1,1);
  return;
}


