// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047c380

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047c380(uint *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  uint *puVar5;
  float *pfVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  uint uVar10;
  float fVar11;
  
  puVar5 = param_1;
  thunk_FUN_00499f90(param_1[0x26],param_1 + 7);
  thunk_FUN_00499f20(param_1[0x26],0x43ff0000,0x42800000,0x42800000);
  uVar10 = param_1[0x22];
  param_1[0x22] = uVar10 + 1;
  if ((int)(uVar10 + 1) < (int)param_1[0x21]) {
    uVar10 = *param_1;
    param_1 = (uint *)0x0;
    if (uVar10 != 0) {
      iVar9 = 0;
      do {
        pfVar6 = (float *)(iVar9 + puVar5[5]);
        *pfVar6 = pfVar6[3] + *pfVar6;
        pfVar6[1] = pfVar6[4] + pfVar6[1];
        pfVar6[2] = pfVar6[5] + pfVar6[2];
        pfVar6[3] = pfVar6[3] + pfVar6[6];
        pfVar6[4] = pfVar6[4] + pfVar6[7];
        pfVar6[5] = pfVar6[5] + pfVar6[8];
        pfVar6[0x12] = (float)((int)pfVar6[0x12] + 1);
        puVar1 = (undefined4 *)(iVar9 + puVar5[5]);
        uVar8 = *puVar1;
        uVar2 = puVar1[1];
        uVar3 = puVar1[2];
        fVar11 = ((float)_DAT_004c7070 -
                 (float)*(int *)(iVar9 + 0x48 + puVar5[5]) / (float)(int)puVar5[0x21]) *
                 (float)_DAT_004c74a0;
        if (fVar11 < _DAT_004c7084) {
          fVar11 = _DAT_004c7084;
        }
        iVar4 = puVar1[0x15];
        fVar11 = fVar11 * (float)_DAT_004c7988 * (float)puVar1[0xf] * (float)_DAT_004c74e0;
        *(float *)(iVar4 + 0x1c) = fVar11;
        *(float *)(iVar4 + 0x20) = fVar11;
        puVar1 = *(undefined4 **)(iVar9 + 0x54 + puVar5[5]);
        *puVar1 = 0;
        puVar1[1] = 0;
        puVar1[2] = 0;
        uVar10 = puVar5[0x22];
        iVar4 = *(int *)(iVar9 + 0x54 + puVar5[5]);
        *(short *)(iVar4 + 0x3c) = (short)(uVar10 & 0x3f) * 0x400;
        *(undefined4 *)(iVar4 + 0xc) = uVar8;
        *(undefined4 *)(iVar4 + 0x10) = uVar2;
        *(undefined4 *)(iVar4 + 0x14) = uVar3;
        *(undefined2 *)(iVar4 + 0x38) = 0;
        *(undefined2 *)(iVar4 + 0x3a) = 0;
        *(byte *)(iVar4 + 0x3f) =
             ((uVar10 & 0x3f) == 0x3fffc0) << 4 | *(byte *)(iVar4 + 0x3f) & 0xef | 0xc;
        uVar10 = *(uint *)(iVar9 + 0x44 + puVar5[5]);
        iVar4 = iVar9 + puVar5[5];
        iVar7 = __ftol();
        iVar9 = iVar9 + 0x60;
        *(uint *)(*(int *)(iVar4 + 0x54) + 0x34) = uVar10 & 0xffffff | iVar7 << 0x18;
        param_1 = (uint *)((int)param_1 + 1);
      } while (param_1 < *puVar5);
    }
    if ((int)puVar5[0x22] < 0xf) {
      uVar10 = puVar5[0x26];
      fVar11 = (float)(int)((0xf - puVar5[0x22]) * 0x30);
    }
    else {
      uVar10 = puVar5[0x26];
      fVar11 = 0.0;
    }
    thunk_FUN_00499f60(uVar10,fVar11);
    if ((puVar5[0x22] == 5) && (puVar5[0x19] == 99)) {
      uVar8 = thunk_FUN_0049e5c0(s_charact_ouch_004ddff8,1,&DAT_00578d24,0x44800000,0x45000000,0,0);
      thunk_FUN_0049e620(uVar8);
    }
    return;
  }
  thunk_FUN_004790a0(param_1,1);
  return;
}


