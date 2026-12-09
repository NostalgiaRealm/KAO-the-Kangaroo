/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402c20 thunk_FUN_0047b830
 * Signature and identifiers may be inferred. Body: 00402c20-00402c24
 * Decompiler message: 
 */

void thunk_FUN_0047b830(uint *param_1)

{
  undefined4 *puVar1;
  float fVar2;
  uint uVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  int iVar8;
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
        uVar3 = param_1[5];
        puVar1 = (undefined4 *)(iVar11 + uVar3);
        if (*(float *)(iVar11 + 0x34 + uVar3) <= *(float *)(iVar11 + 4 + uVar3)) {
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
            iVar8 = *(int *)(iVar11 + 0x54 + param_1[5]);
            if (iVar8 != -1) {
              *(byte *)(iVar8 + 0x3f) = *(byte *)(iVar8 + 0x3f) & 0xfe | 2;
              *(undefined4 *)(iVar11 + 0x54 + param_1[5]) = 0xffffffff;
            }
          }
        }
        pfVar9 = (float *)(param_1[5] + iVar11);
        fVar4 = *pfVar9;
        fVar5 = pfVar9[1];
        fVar6 = pfVar9[2];
        fVar7 = pfVar9[0x15];
        if (fVar7 != -NAN) {
          fVar12 = (float10)fcos((float10)(int)pfVar9[0x12] * (float10)0.13955555555555557);
          fVar12 = (float10)pfVar9[0xf] * (float10)16.0 * fVar12;
          fVar2 = pfVar9[0xf];
          *(float *)((int)fVar7 + 0x1c) = fVar2 * 8.0;
          *(float *)((int)fVar7 + 0x20) = fVar2 * 8.0;
          iVar8 = *(int *)(iVar11 + 0x54 + param_1[5]);
          *(float *)(iVar8 + 0xc) = (float)((float10)(uVar10 & 1) * fVar12 + (float10)fVar4);
          *(undefined2 *)(iVar8 + 0x38) = 0;
          *(undefined2 *)(iVar8 + 0x3a) = 0;
          *(float *)(iVar8 + 0x10) = fVar5;
          *(undefined2 *)(iVar8 + 0x3c) = 0;
          *(float *)(iVar8 + 0x14) = (float)((float10)(uVar10 - 1 & 1) * fVar12 + (float10)fVar6);
          *(byte *)(iVar8 + 0x3f) = *(byte *)(iVar8 + 0x3f) | 0x1c;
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

