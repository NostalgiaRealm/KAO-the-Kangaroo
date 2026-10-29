/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0048fe60 FUN_0048fe60
 * Signature and identifiers may be inferred. Body: 0048fe60-0049028a
 * Decompiler message: 
 */

void FUN_0048fe60(uint *param_1)

{
  uint *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  ulonglong uVar4;
  float *pfVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  float fVar11;
  short sStack_8c;
  byte bStack_8a;
  undefined1 uStack_89;
  float fStack_88;
  float fStack_84;
  uint local_80;
  undefined4 uStack_7c;
  float fStack_78;
  undefined1 auStack_74 [12];
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_2c;
  undefined4 uStack_4;
  
  param_1[0x22] = param_1[0x22] + 1;
  if ((((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] <= (int)param_1[0x25])) &&
     (param_1[0x19] == 0)) {
    puVar1 = param_1 + 7;
    (*(code *)param_1[3])(*param_1 * 0x60 + param_1[5],puVar1);
    uVar7 = *param_1 + 1;
    *param_1 = uVar7;
    if ((int)uVar7 < (int)param_1[1]) {
      (*(code *)param_1[3])(uVar7 * 0x60 + param_1[5],puVar1);
      uVar7 = *param_1 + 1;
      *param_1 = uVar7;
      if ((int)uVar7 < (int)param_1[1]) {
        (*(code *)param_1[3])(uVar7 * 0x60 + param_1[5],puVar1);
        *param_1 = *param_1 + 1;
      }
    }
    param_1[0x25] = 0;
  }
  iVar9 = 0;
  param_1[0x25] = param_1[0x25] + 1;
  local_80 = 0;
  if (*param_1 != 0) {
    iVar10 = 0;
    do {
      pfVar5 = (float *)(iVar10 + param_1[5]);
      *pfVar5 = pfVar5[3] + *pfVar5;
      pfVar5[1] = pfVar5[4] + pfVar5[1];
      pfVar5[2] = pfVar5[5] + pfVar5[2];
      pfVar5[3] = pfVar5[3] + pfVar5[6];
      pfVar5[4] = pfVar5[4] + pfVar5[7];
      pfVar5[5] = pfVar5[5] + pfVar5[8];
      pfVar5[0x12] = (float)((int)pfVar5[0x12] + 1);
      uVar7 = param_1[5];
      if (*(int *)(iVar10 + 0x4c + uVar7) < *(int *)(iVar10 + 0x48 + uVar7)) {
        if (param_1[0x19] == 0) {
          (*(code *)param_1[3])(iVar10 + uVar7,param_1 + 7);
          goto LAB_0048ff8c;
        }
      }
      else {
LAB_0048ff8c:
        iVar9 = iVar9 + 1;
        sStack_8c = (short)iVar9;
        bStack_8a = (byte)((uint)iVar9 >> 0x10);
        uStack_89 = (undefined1)((uint)iVar9 >> 0x18);
        puVar2 = (undefined4 *)(iVar10 + param_1[5]);
        uVar6 = puVar2[1];
        uStack_4 = puVar2[2];
        fStack_78 = (float)(int)puVar2[0x12];
        iVar9 = puVar2[0x15];
        fVar11 = (float)puVar2[0xf];
        iVar8 = puVar2[0x12] << 6;
        *(undefined4 *)(iVar9 + 0xc) = *puVar2;
        *(undefined4 *)(iVar9 + 0x10) = uVar6;
        *(short *)(iVar9 + 0x3c) = (short)iVar8;
        *(undefined4 *)(iVar9 + 0x14) = uStack_4;
        *(undefined2 *)(iVar9 + 0x38) = 0;
        *(undefined2 *)(iVar9 + 0x3a) = 0;
        *(byte *)(iVar9 + 0x3f) = (iVar8 == -0x10000) << 4 | *(byte *)(iVar9 + 0x3f) & 0xef | 0xc;
        fVar11 = fVar11 - fStack_78 * 0.01;
        iVar9 = *(int *)(iVar10 + 0x54 + param_1[5]);
        *(float *)(iVar9 + 0x1c) = fVar11;
        *(float *)(iVar9 + 0x20) = fVar11;
        puVar2 = *(undefined4 **)(iVar10 + 0x54 + param_1[5]);
        *puVar2 = 0;
        puVar2[1] = 0;
        puVar2[2] = 0;
        uVar7 = param_1[5];
        uVar3 = *(uint *)(iVar10 + 0x44 + uVar7);
        iVar8 = __ftol();
        iVar9 = CONCAT13(uStack_89,CONCAT12(bStack_8a,sStack_8c));
        *(uint *)(*(int *)(iVar10 + uVar7 + 0x54) + 0x34) = uVar3 & 0xffffff | iVar8 << 0x18;
      }
      local_80 = local_80 + 1;
      iVar10 = iVar10 + 0x60;
    } while (local_80 < *param_1);
  }
  if ((param_1[0x19] != 0) && (param_1[0x19] != 0xffffffff)) {
    param_1[0x19] = 0xffffffff;
    fStack_88 = DAT_0056591c - 32.0;
    sStack_8c = SUB42(DAT_00565918,0);
    bStack_8a = (byte)((uint)DAT_00565918 >> 0x10);
    uStack_89 = (undefined1)((uint)DAT_00565918 >> 0x18);
    fStack_68 = DAT_00565918 - 20.0;
    fStack_84 = DAT_00565920;
    fStack_64 = fStack_88 - 20.0;
    uStack_3c = 0;
    uStack_40 = 0;
    uStack_2c = 1;
    fStack_60 = DAT_00565920 - 20.0;
    fStack_5c = DAT_00565918 + 20.0;
    fStack_58 = fStack_88 + 20.0;
    fStack_54 = DAT_00565920 + 20.0;
    FUN_00477a10(0x1e,auStack_74,0);
    uVar6 = thunk_FUN_0049e5c0(s_engine_glove_004de224,1,&sStack_8c,0x44000000,0x44800000,0,0);
    thunk_FUN_0049e620(uVar6);
  }
  if (param_1[0x26] != 0xffffffff) {
    thunk_FUN_00499f90(param_1[0x26],param_1 + 7);
    fStack_88 = 0.0;
    uVar7 = *(uint *)(param_1[5] + 0x44);
    bStack_8a = (byte)(uVar7 >> 0x10);
    uStack_7c = 0;
    local_80 = (uVar7 >> 8 & 0xff) << 1;
    sStack_8c = (ushort)bStack_8a << 1;
    uStack_89 = 0;
    uVar4 = (ulonglong)bStack_8a;
    bStack_8a = 0;
    thunk_FUN_00499f20(param_1[0x26],(float)(uVar4 << 1),(float)local_80,
                       (float)((uVar7 & 0xff) << 1));
    if (param_1[0x19] == 0) {
      uVar7 = param_1[0x26];
      fVar11 = 512.0;
    }
    else {
      uVar3 = *param_1;
      uStack_7c = 0;
      sStack_8c = (short)uVar3;
      bStack_8a = (byte)(uVar3 >> 0x10);
      uStack_89 = (undefined1)(uVar3 >> 0x18);
      local_80 = uVar3 - iVar9;
      uVar7 = param_1[0x26];
      fVar11 = (1.0 - (float)local_80 / (float)(int)uVar3) * 512.0;
    }
    thunk_FUN_00499f60(uVar7,fVar11);
  }
  if ((iVar9 == 0) && (param_1[0x19] != 0)) {
    thunk_FUN_004790a0(param_1,1);
  }
  param_1[7] = (uint)DAT_00565918;
  param_1[8] = (uint)DAT_0056591c;
  param_1[9] = (uint)DAT_00565920;
  return;
}

