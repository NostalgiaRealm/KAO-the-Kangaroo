// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047ceb0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047ceb0(uint *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint uVar7;
  float fVar8;
  float fVar9;
  ushort uVar10;
  float *pfVar11;
  int iVar12;
  uint local_2c;
  int local_28;
  
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    thunk_FUN_0047cd00(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  param_1[0x25] = param_1[0x25] + 1;
  param_1[0x22] = param_1[0x22] + 1;
  local_2c = 0;
  if (*param_1 != 0) {
    local_28 = 0;
    do {
      pfVar11 = (float *)(local_28 + param_1[5]);
      *pfVar11 = *pfVar11 + pfVar11[3];
      pfVar11[1] = pfVar11[4] + pfVar11[1];
      pfVar11[2] = pfVar11[5] + pfVar11[2];
      pfVar11[3] = pfVar11[3] + pfVar11[6];
      pfVar11[4] = pfVar11[4] + pfVar11[7];
      pfVar11[5] = pfVar11[5] + pfVar11[8];
      pfVar11[0x12] = (float)((int)pfVar11[0x12] + 1);
      uVar3 = param_1[5];
      if (*(int *)(local_28 + 0x4c + uVar3) < *(int *)(local_28 + 0x48 + uVar3)) {
        thunk_FUN_0047cd00(local_28 + uVar3,param_1 + 7);
      }
      puVar1 = (undefined4 *)(local_28 + param_1[5]);
      uVar4 = *puVar1;
      uVar5 = puVar1[1];
      uVar6 = puVar1[2];
      if (*(float *)(local_28 + 0x40 + param_1[5]) < (float)_DAT_004c7230) {
        puVar1[0x10] = (float)puVar1[0x10] + (float)_DAT_004c7290;
      }
      else {
        puVar1[0x10] = 0x3f800000;
      }
      uVar3 = *(uint *)(local_28 + 0x48 + param_1[5]);
      iVar2 = local_28 + param_1[5];
      if (param_1[0x19] == 0) {
        uVar7 = param_1[0x17];
        fVar9 = *(float *)(iVar2 + 0x3c) * _DAT_004c7134;
        iVar2 = *(int *)(iVar2 + 0x54);
        *(undefined2 *)(iVar2 + 0x38) = 0;
        *(undefined2 *)(iVar2 + 0x3a) = 0;
        *(ushort *)(iVar2 + 0x3c) = (ushort)(byte)uVar3 << 8;
        *(undefined4 *)(iVar2 + 0xc) = uVar4;
        fVar8 = (float)_DAT_004c7180;
        *(undefined4 *)(iVar2 + 0x10) = uVar5;
        fVar8 = (fVar9 + (float)(int)uVar3) * (float)(int)uVar7 * fVar8 + (float)_DAT_004c72b0;
        *(undefined4 *)(iVar2 + 0x14) = uVar6;
        *(byte *)(iVar2 + 0x3f) =
             ((uVar3 & 0xff) == 0xffff00) << 4 | *(byte *)(iVar2 + 0x3f) & 0xef | 0xc;
      }
      else {
        fVar8 = (float)param_1[0x17] *
                (*(float *)(iVar2 + 0x3c) * _DAT_004c7118 *
                 ((float)_DAT_004c7070 -
                 ((float)_DAT_004c7070 - (float)(int)uVar3 / (float)*(int *)(iVar2 + 0x4c)) *
                 (float)_DAT_004c74a0 * (float)_DAT_004c79b8) + (float)_DAT_004c79a8) *
                (float)_DAT_004c7180 + (float)_DAT_004c72a0;
        fpatan((float10)(float)param_1[0xf] - (float10)(float)param_1[0xc],
               (float10)(float)param_1[0xd] - (float10)(float)param_1[10]);
        FUN_004b314a();
        uVar10 = __ftol();
        iVar2 = *(int *)(iVar2 + 0x54);
        *(ushort *)(iVar2 + 0x3a) = uVar10;
        *(undefined4 *)(iVar2 + 0xc) = uVar4;
        *(short *)(iVar2 + 0x3c) = (short)(uVar3 & 0x3ff) * 0x40;
        *(undefined2 *)(iVar2 + 0x38) = 0;
        *(undefined4 *)(iVar2 + 0x10) = uVar5;
        *(undefined4 *)(iVar2 + 0x14) = uVar6;
        *(byte *)(iVar2 + 0x3f) =
             (((uVar3 & 0x3ff) == 0x3fffc00) << 1 | uVar10 == 0xffff0000) << 3 |
             *(byte *)(iVar2 + 0x3f) & 0xe3;
      }
      iVar2 = *(int *)(local_28 + 0x54 + param_1[5]);
      *(float *)(iVar2 + 0x1c) = fVar8;
      *(float *)(iVar2 + 0x20) = fVar8;
      iVar2 = local_28 + param_1[5];
      iVar12 = __ftol();
      local_28 = local_28 + 0x60;
      *(uint *)(*(int *)(iVar2 + 0x54) + 0x34) = iVar12 << 0x18 | *(uint *)(iVar2 + 0x44) & 0xffffff
      ;
      local_2c = local_2c + 1;
    } while (local_2c < *param_1);
  }
  return;
}


