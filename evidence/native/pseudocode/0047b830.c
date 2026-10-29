// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047b830

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047b830(uint *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  float fVar8;
  float *pfVar9;
  uint uVar10;
  int iVar11;
  float10 fVar12;
  uint uStack_8c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  
  uStack_8c = 0;
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    thunk_FUN_0047b6b0(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  uVar10 = 0;
  param_1[0x25] = param_1[0x25] + 1;
  if (*param_1 != 0) {
    iVar11 = 0;
    do {
      pfVar9 = (float *)(iVar11 + param_1[5]);
      if (*(int *)(iVar11 + 0x54 + param_1[5]) == -1) {
        uStack_8c = uStack_8c + 1;
      }
      else {
        *pfVar9 = pfVar9[3] + *pfVar9;
        pfVar9[1] = pfVar9[4] + pfVar9[1];
        pfVar9[2] = pfVar9[5] + pfVar9[2];
        pfVar9[3] = pfVar9[3] + pfVar9[6];
        pfVar9[4] = pfVar9[4] + pfVar9[7];
        pfVar9[5] = pfVar9[5] + pfVar9[8];
        pfVar9[0x12] = (float)((int)pfVar9[0x12] + 1);
        uVar2 = param_1[5];
        puVar1 = (undefined4 *)(iVar11 + uVar2);
        if (*(float *)(iVar11 + 0x34 + uVar2) <= *(float *)(iVar11 + 4 + uVar2)) {
          if (param_1[0x19] == 0) {
            uStack_68 = *puVar1;
            uStack_60 = puVar1[2];
            uStack_64 = puVar1[0xd];
            uStack_34 = 2;
            uStack_30 = __ftol();
            uStack_2c = 10;
            FUN_00477a10(6,&uStack_68,0);
          }
          if (param_1[0x17] == 0) {
            thunk_FUN_0047b6b0(iVar11 + param_1[5],param_1 + 7);
          }
          else {
            iVar7 = *(int *)(iVar11 + 0x54 + param_1[5]);
            if (iVar7 != -1) {
              *(byte *)(iVar7 + 0x3f) = *(byte *)(iVar7 + 0x3f) & 0xfe | 2;
              *(undefined4 *)(iVar11 + 0x54 + param_1[5]) = 0xffffffff;
            }
          }
        }
        pfVar9 = (float *)(param_1[5] + iVar11);
        fVar3 = *pfVar9;
        fVar4 = pfVar9[1];
        fVar5 = pfVar9[2];
        fVar6 = pfVar9[0x15];
        if (fVar6 != -NAN) {
          fVar12 = (float10)fcos((float10)(int)pfVar9[0x12] * (float10)_DAT_004c7968);
          fVar12 = (float10)pfVar9[0xf] * (float10)_DAT_004c7134 * fVar12;
          fVar8 = pfVar9[0xf] * _DAT_004c74f4;
          *(float *)((int)fVar6 + 0x1c) = fVar8;
          *(float *)((int)fVar6 + 0x20) = fVar8;
          iVar7 = *(int *)(iVar11 + 0x54 + param_1[5]);
          *(float *)(iVar7 + 0xc) = (float)((float10)(uVar10 & 1) * fVar12 + (float10)fVar3);
          *(undefined2 *)(iVar7 + 0x38) = 0;
          *(undefined2 *)(iVar7 + 0x3a) = 0;
          *(float *)(iVar7 + 0x10) = fVar4;
          *(undefined2 *)(iVar7 + 0x3c) = 0;
          *(float *)(iVar7 + 0x14) = (float)((float10)(uVar10 - 1 & 1) * fVar12 + (float10)fVar5);
          *(byte *)(iVar7 + 0x3f) = *(byte *)(iVar7 + 0x3f) | 0x1c;
        }
      }
      uVar10 = uVar10 + 1;
      iVar11 = iVar11 + 0x60;
    } while (uVar10 < *param_1);
  }
  if ((param_1[0x17] == 1) && (uStack_8c == param_1[1])) {
    thunk_FUN_004790a0(param_1,1);
  }
  return;
}


