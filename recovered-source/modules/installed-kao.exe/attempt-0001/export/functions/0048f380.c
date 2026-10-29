/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0048f380 FUN_0048f380
 * Signature and identifiers may be inferred. Body: 0048f380-0048f7b4
 * Decompiler message: 
 */

void FUN_0048f380(uint *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  float fVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  float *pfVar8;
  int iVar9;
  bool bVar10;
  uint local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  undefined4 local_34;
  float local_30;
  undefined4 local_2c;
  undefined4 local_20;
  undefined1 local_1c [28];
  
  param_1[0x22] = param_1[0x22] + 1;
  local_50 = 0;
  iVar9 = 0;
  if (*param_1 != 0) {
    while( true ) {
      pfVar8 = (float *)(iVar9 + param_1[5]);
      *pfVar8 = pfVar8[3] + *pfVar8;
      pfVar8[1] = pfVar8[4] + pfVar8[1];
      pfVar8[2] = pfVar8[5] + pfVar8[2];
      thunk_FUN_00478eb0(pfVar8 + 3,pfVar8 + 3,pfVar8 + 6);
      pfVar8[0x12] = (float)((int)pfVar8[0x12] + 1);
      uVar7 = param_1[0x22] & 0x80000001;
      bVar10 = uVar7 == 0;
      if ((int)uVar7 < 0) {
        bVar10 = (uVar7 - 1 | 0xfffffffe) == 0xffffffff;
      }
      if (bVar10) {
        pfVar8 = (float *)(iVar9 + param_1[5]);
        local_4c = pfVar8[3];
        local_44 = pfVar8[5];
        fVar3 = SQRT(local_4c * local_4c + local_44 * local_44);
        if (0.0 < fVar3) {
          fVar3 = 1.0 / fVar3;
          local_4c = local_4c * fVar3;
          local_44 = local_44 * fVar3;
        }
        local_4c = local_4c * 16.0 + *pfVar8;
        local_44 = local_44 * 16.0 + pfVar8[2];
        local_48 = pfVar8[1] + 0.0 + 40.0;
        iVar5 = thunk_FUN_00425240(0,1,&local_4c,0x41800000,1);
        if ((iVar5 != 0) && (iVar5 = thunk_FUN_00425240(0,1,&local_4c,0x40800000,2), iVar5 != 0)) {
          *(float *)(iVar9 + 0x14 + param_1[5]) = *(float *)(iVar9 + 0x14 + param_1[5]) * -0.9;
          *(float *)(iVar9 + 0xc + param_1[5]) = *(float *)(iVar9 + 0xc + param_1[5]) * -0.9;
          *(float *)(iVar9 + 0x20 + param_1[5]) = *(float *)(iVar9 + 0x20 + param_1[5]) * -1.0;
          *(float *)(iVar9 + 0x18 + param_1[5]) = *(float *)(iVar9 + 0x18 + param_1[5]) * -1.0;
        }
      }
      else {
        puVar4 = (undefined4 *)(iVar9 + param_1[5]);
        local_34 = *puVar4;
        local_30 = (float)puVar4[1] + 16.0;
        local_2c = puVar4[2];
        thunk_FUN_00444d60(&local_34,local_1c,1,0);
        iVar5 = iVar9 + param_1[5];
        if (*(float *)(iVar5 + 4) <= local_30 + 32.0) {
          *(float *)(iVar5 + 0x10) = *(float *)(iVar5 + 0x10) * -0.5;
          *(float *)(iVar9 + 4 + param_1[5]) = local_30 + 32.1;
        }
      }
      local_48 = DAT_00578d28 + 32.0;
      local_4c = DAT_00578d24;
      local_44 = DAT_00578d2c;
      pfVar8 = (float *)(iVar9 + param_1[5]);
      local_40 = DAT_00578d24 - *pfVar8;
      local_3c = local_48 - pfVar8[1];
      local_38 = DAT_00578d2c - pfVar8[2];
      if (((local_40 * local_40 + local_3c * local_3c + local_38 * local_38 <=
            (pfVar8[0xf] + 16.0) * (pfVar8[0xf] + 16.0)) && (param_1[0x16] != 0)) &&
         (iVar5 = thunk_FUN_00463690(DAT_00578d1c._2_2_,0x14,0), iVar5 != 0)) {
        *(undefined4 *)(param_1[5] + iVar9 + 0x48) = *(undefined4 *)(param_1[5] + iVar9 + 0x4c);
      }
      puVar4 = (undefined4 *)(iVar9 + param_1[5]);
      local_4c = (float)puVar4[3];
      local_44 = (float)puVar4[5];
      local_48 = 0.0;
      if (SQRT(local_4c * local_4c + local_44 * local_44) <= 1.0) break;
      uVar1 = *puVar4;
      uVar2 = puVar4[1];
      local_20 = puVar4[2];
      iVar5 = puVar4[0x15];
      *(undefined4 *)(iVar5 + 0x1c) = 0x42400000;
      *(undefined4 *)(iVar5 + 0x20) = 0x42400000;
      puVar4 = *(undefined4 **)(iVar9 + 0x54 + param_1[5]);
      *puVar4 = 0;
      puVar4[1] = 0;
      puVar4[2] = 0;
      iVar6 = __ftol();
      iVar5 = *(int *)(iVar9 + 0x54 + param_1[5]);
      *(short *)(iVar5 + 0x3c) = (short)iVar6;
      *(undefined4 *)(iVar5 + 0xc) = uVar1;
      *(undefined4 *)(iVar5 + 0x10) = uVar2;
      *(undefined4 *)(iVar5 + 0x14) = local_20;
      *(undefined2 *)(iVar5 + 0x38) = 0;
      *(undefined2 *)(iVar5 + 0x3a) = 0;
      *(byte *)(iVar5 + 0x3f) = (iVar6 == -0x10000) << 4 | *(byte *)(iVar5 + 0x3f) & 0xef | 0xc;
      iVar5 = __ftol();
      *(uint *)(*(int *)(iVar9 + 0x54 + param_1[5]) + 0x34) = iVar5 << 0x18 | 0x909090;
      local_50 = local_50 + 1;
      iVar9 = iVar9 + 0x60;
      if (*param_1 <= local_50) {
        return;
      }
    }
    thunk_FUN_004790a0(param_1,1);
  }
  return;
}

