/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0047ceb0 FUN_0047ceb0
 * Signature and identifiers may be inferred. Body: 0047ceb0-0047d19b
 * Decompiler message: 
 */

void FUN_0047ceb0(uint *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  float fVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  uint uVar8;
  ushort uVar9;
  float *pfVar10;
  int iVar11;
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
      pfVar10 = (float *)(local_28 + param_1[5]);
      *pfVar10 = *pfVar10 + pfVar10[3];
      pfVar10[1] = pfVar10[4] + pfVar10[1];
      pfVar10[2] = pfVar10[5] + pfVar10[2];
      pfVar10[3] = pfVar10[3] + pfVar10[6];
      pfVar10[4] = pfVar10[4] + pfVar10[7];
      pfVar10[5] = pfVar10[5] + pfVar10[8];
      pfVar10[0x12] = (float)((int)pfVar10[0x12] + 1);
      uVar4 = param_1[5];
      if (*(int *)(local_28 + 0x4c + uVar4) < *(int *)(local_28 + 0x48 + uVar4)) {
        thunk_FUN_0047cd00(local_28 + uVar4,param_1 + 7);
      }
      puVar1 = (undefined4 *)(local_28 + param_1[5]);
      uVar5 = *puVar1;
      uVar6 = puVar1[1];
      uVar7 = puVar1[2];
      if (*(float *)(local_28 + 0x40 + param_1[5]) < 0.9) {
        puVar1[0x10] = (float)puVar1[0x10] + 0.05;
      }
      else {
        puVar1[0x10] = 0x3f800000;
      }
      uVar4 = *(uint *)(local_28 + 0x48 + param_1[5]);
      iVar2 = local_28 + param_1[5];
      if (param_1[0x19] == 0) {
        uVar8 = param_1[0x17];
        fVar3 = *(float *)(iVar2 + 0x3c);
        iVar2 = *(int *)(iVar2 + 0x54);
        *(undefined2 *)(iVar2 + 0x38) = 0;
        *(undefined2 *)(iVar2 + 0x3a) = 0;
        *(ushort *)(iVar2 + 0x3c) = (ushort)(byte)uVar4 << 8;
        *(undefined4 *)(iVar2 + 0xc) = uVar5;
        *(undefined4 *)(iVar2 + 0x10) = uVar6;
        fVar3 = (fVar3 * 16.0 + (float)(int)uVar4) * (float)(int)uVar8 * 0.01 + 32.0;
        *(undefined4 *)(iVar2 + 0x14) = uVar7;
        *(byte *)(iVar2 + 0x3f) =
             ((uVar4 & 0xff) == 0xffff00) << 4 | *(byte *)(iVar2 + 0x3f) & 0xef | 0xc;
      }
      else {
        fVar3 = (float)param_1[0x17] *
                (*(float *)(iVar2 + 0x3c) * 32.0 *
                 (1.0 - (1.0 - (float)(int)uVar4 / (float)*(int *)(iVar2 + 0x4c)) * 255.0 *
                        0.00390625) + 40.0) * 0.01 + 64.0;
        fpatan((float10)(float)param_1[0xf] - (float10)(float)param_1[0xc],
               (float10)(float)param_1[0xd] - (float10)(float)param_1[10]);
        FUN_004b314a();
        uVar9 = __ftol();
        iVar2 = *(int *)(iVar2 + 0x54);
        *(ushort *)(iVar2 + 0x3a) = uVar9;
        *(undefined4 *)(iVar2 + 0xc) = uVar5;
        *(short *)(iVar2 + 0x3c) = (short)(uVar4 & 0x3ff) * 0x40;
        *(undefined2 *)(iVar2 + 0x38) = 0;
        *(undefined4 *)(iVar2 + 0x10) = uVar6;
        *(undefined4 *)(iVar2 + 0x14) = uVar7;
        *(byte *)(iVar2 + 0x3f) =
             (((uVar4 & 0x3ff) == 0x3fffc00) << 1 | uVar9 == 0xffff0000) << 3 |
             *(byte *)(iVar2 + 0x3f) & 0xe3;
      }
      iVar2 = *(int *)(local_28 + 0x54 + param_1[5]);
      *(float *)(iVar2 + 0x1c) = fVar3;
      *(float *)(iVar2 + 0x20) = fVar3;
      iVar2 = local_28 + param_1[5];
      iVar11 = __ftol();
      local_28 = local_28 + 0x60;
      *(uint *)(*(int *)(iVar2 + 0x54) + 0x34) = iVar11 << 0x18 | *(uint *)(iVar2 + 0x44) & 0xffffff
      ;
      local_2c = local_2c + 1;
    } while (local_2c < *param_1);
  }
  return;
}

