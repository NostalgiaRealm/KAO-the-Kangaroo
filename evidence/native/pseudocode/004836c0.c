// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004836c0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004836c0(uint *param_1)

{
  float fVar1;
  float fVar2;
  uint *puVar3;
  int iVar4;
  float *pfVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar8;
  uint uVar9;
  uint uVar10;
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  undefined4 local_24;
  float local_20;
  undefined4 local_1c;
  undefined4 local_18;
  float local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  puVar3 = param_1;
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    thunk_FUN_00483500(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  param_1[0x25] = param_1[0x25] + 1;
  param_1[0x22] = param_1[0x22] + 1;
  local_20 = DAT_00578d28 + _DAT_004c7b28;
  local_1c = DAT_00578d2c;
  local_10 = DAT_00578d2c;
  uVar9 = *param_1;
  local_14 = DAT_00578d28 + _DAT_004c7774;
  local_24 = DAT_00578d24;
  local_18 = DAT_00578d24;
  local_30 = 65535.0;
  local_2c = 65535.0;
  local_28 = 65535.0;
  local_3c = -65535.0;
  local_38 = -65535.0;
  local_34 = -65535.0;
  if (uVar9 != 0) {
    pfVar5 = (float *)param_1[5];
    uVar10 = uVar9;
    do {
      if (pfVar5[0x17] != 0.0) {
        if (*pfVar5 < local_30) {
          local_30 = *pfVar5;
        }
        if (pfVar5[1] < local_2c) {
          local_2c = pfVar5[1];
        }
        if (pfVar5[2] < local_28) {
          local_28 = pfVar5[2];
        }
        if (local_3c < *pfVar5) {
          local_3c = *pfVar5;
        }
        if (local_38 < pfVar5[1]) {
          local_38 = pfVar5[1];
        }
        if (local_34 < pfVar5[2]) {
          local_34 = pfVar5[2];
        }
      }
      pfVar5 = pfVar5 + 0x18;
      uVar10 = uVar10 - 1;
    } while (uVar10 != 0);
  }
  fVar2 = (float)*(int *)(uVar9 * 0x60 + -0x18 + param_1[5]) /
          (float)*(int *)(uVar9 * 0x60 + param_1[5] + -0x14);
  if (fVar2 < (float)_DAT_004c77b0) {
    thunk_FUN_00474830(&local_30,&local_3c,0x42200000);
    thunk_FUN_00474830(&local_30,&local_3c,0x428c0000);
  }
  iVar4 = thunk_FUN_004920f0(&local_30,&local_3c,&local_24,0x42400000);
  uVar8 = extraout_var;
  if ((((iVar4 != 0) ||
       (iVar4 = thunk_FUN_004920f0(&local_30,&local_3c,&local_18,0x42200000),
       uVar8 = extraout_var_00, iVar4 != 0)) && (param_1[0x19] != 1)) &&
     (fVar2 < (float)_DAT_004c77b0)) {
    thunk_FUN_00463690(CONCAT22(uVar8,DAT_00578d1c._2_2_),0x14,0);
  }
  uVar9 = 0;
  if (*param_1 != 0) {
    iVar4 = 0;
    do {
      pfVar5 = (float *)(puVar3[5] + iVar4);
      *pfVar5 = pfVar5[3] + *pfVar5;
      pfVar5[1] = pfVar5[4] + pfVar5[1];
      pfVar5[2] = pfVar5[5] + pfVar5[2];
      pfVar5[3] = pfVar5[3] + pfVar5[6];
      pfVar5[4] = pfVar5[4] + pfVar5[7];
      pfVar5[5] = pfVar5[5] + pfVar5[8];
      pfVar5[0x12] = (float)((int)pfVar5[0x12] + 1);
      uVar10 = puVar3[5];
      if (*(int *)(uVar10 + 0x48 + iVar4) < *(int *)(uVar10 + 0x4c + iVar4)) {
LAB_00483968:
        pfVar5 = (float *)(puVar3[5] + 0x40 + iVar4);
        if (*(float *)(puVar3[5] + 0x40 + iVar4) <= (float)_DAT_004c7230) {
          *pfVar5 = *pfVar5 + (float)_DAT_004c7470;
        }
        else {
          *pfVar5 = 1.0;
        }
        puVar7 = (undefined4 *)(puVar3[5] + iVar4);
        local_c = *puVar7;
        local_8 = puVar7[1];
        local_4 = puVar7[2];
        param_1 = (uint *)(((float)_DAT_004c7070 -
                           (float)(int)puVar7[0x12] / (float)(int)puVar7[0x13]) *
                           (float)puVar7[0x10] * (float)_DAT_004c74a0);
      }
      else {
        if (puVar3[0x22] < puVar3[0x17]) {
          thunk_FUN_00483500(uVar10 + iVar4,puVar3 + 7);
          goto LAB_00483968;
        }
        *(undefined4 *)(uVar10 + iVar4 + 0x5c) = 0;
        param_1 = (uint *)0x0;
      }
      iVar6 = *(int *)(puVar3[5] + iVar4 + 0x54);
      fVar1 = (float)(*(int *)(puVar3[5] + 0x48 + iVar4) + 0x20);
      *(float *)(iVar6 + 0x1c) = fVar1;
      *(float *)(iVar6 + 0x20) = fVar1;
      uVar10 = puVar3[5];
      iVar6 = __ftol();
      *(uint *)(*(int *)(uVar10 + iVar4 + 0x54) + 0x34) =
           iVar6 << 0x18 | *(uint *)(uVar10 + iVar4 + 0x44) & 0xffffff;
      iVar6 = *(int *)(puVar3[5] + iVar4 + 0x54);
      uVar10 = ((uVar9 & 1) * 2 + -1) * *(int *)(puVar3[5] + iVar4 + 0x48) & 0x3f;
      *(short *)(iVar6 + 0x3c) = (short)uVar10 * 0x400;
      *(undefined4 *)(iVar6 + 0xc) = local_c;
      *(undefined4 *)(iVar6 + 0x10) = local_8;
      *(undefined4 *)(iVar6 + 0x14) = local_4;
      *(undefined2 *)(iVar6 + 0x38) = 0;
      *(undefined2 *)(iVar6 + 0x3a) = 0;
      iVar4 = iVar4 + 0x60;
      uVar9 = uVar9 + 1;
      *(byte *)(iVar6 + 0x3f) = (uVar10 == 0x3fffc0) << 4 | *(byte *)(iVar6 + 0x3f) & 0xef | 0xc;
    } while (uVar9 < *puVar3);
  }
  thunk_FUN_0049f750(puVar3[0x27],(float)_DAT_004c7070 - fVar2,0);
  if ((float)param_1 == _DAT_004c7084) {
    thunk_FUN_004790a0(puVar3,1);
  }
  return;
}


