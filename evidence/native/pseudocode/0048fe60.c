// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048fe60

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048fe60(uint *param_1)

{
  uint *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  float fVar4;
  ulonglong uVar5;
  float *pfVar6;
  undefined4 uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  float fVar12;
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
    uVar8 = *param_1 + 1;
    *param_1 = uVar8;
    if ((int)uVar8 < (int)param_1[1]) {
      (*(code *)param_1[3])(uVar8 * 0x60 + param_1[5],puVar1);
      uVar8 = *param_1 + 1;
      *param_1 = uVar8;
      if ((int)uVar8 < (int)param_1[1]) {
        (*(code *)param_1[3])(uVar8 * 0x60 + param_1[5],puVar1);
        *param_1 = *param_1 + 1;
      }
    }
    param_1[0x25] = 0;
  }
  iVar10 = 0;
  param_1[0x25] = param_1[0x25] + 1;
  local_80 = 0;
  if (*param_1 != 0) {
    iVar11 = 0;
    do {
      pfVar6 = (float *)(iVar11 + param_1[5]);
      *pfVar6 = pfVar6[3] + *pfVar6;
      pfVar6[1] = pfVar6[4] + pfVar6[1];
      pfVar6[2] = pfVar6[5] + pfVar6[2];
      pfVar6[3] = pfVar6[3] + pfVar6[6];
      pfVar6[4] = pfVar6[4] + pfVar6[7];
      pfVar6[5] = pfVar6[5] + pfVar6[8];
      pfVar6[0x12] = (float)((int)pfVar6[0x12] + 1);
      uVar8 = param_1[5];
      if (*(int *)(iVar11 + 0x4c + uVar8) < *(int *)(iVar11 + 0x48 + uVar8)) {
        if (param_1[0x19] == 0) {
          (*(code *)param_1[3])(iVar11 + uVar8,param_1 + 7);
          goto LAB_0048ff8c;
        }
      }
      else {
LAB_0048ff8c:
        iVar10 = iVar10 + 1;
        sStack_8c = (short)iVar10;
        bStack_8a = (byte)((uint)iVar10 >> 0x10);
        uStack_89 = (undefined1)((uint)iVar10 >> 0x18);
        puVar2 = (undefined4 *)(iVar11 + param_1[5]);
        uVar7 = puVar2[1];
        uStack_4 = puVar2[2];
        fStack_78 = (float)(int)puVar2[0x12];
        iVar10 = puVar2[0x15];
        fVar12 = (float)puVar2[0xf];
        iVar9 = puVar2[0x12] << 6;
        *(undefined4 *)(iVar10 + 0xc) = *puVar2;
        *(undefined4 *)(iVar10 + 0x10) = uVar7;
        *(short *)(iVar10 + 0x3c) = (short)iVar9;
        fVar4 = (float)_DAT_004c7180;
        *(undefined4 *)(iVar10 + 0x14) = uStack_4;
        *(undefined2 *)(iVar10 + 0x38) = 0;
        *(undefined2 *)(iVar10 + 0x3a) = 0;
        *(byte *)(iVar10 + 0x3f) = (iVar9 == -0x10000) << 4 | *(byte *)(iVar10 + 0x3f) & 0xef | 0xc;
        fVar12 = fVar12 - fStack_78 * fVar4;
        iVar10 = *(int *)(iVar11 + 0x54 + param_1[5]);
        *(float *)(iVar10 + 0x1c) = fVar12;
        *(float *)(iVar10 + 0x20) = fVar12;
        puVar2 = *(undefined4 **)(iVar11 + 0x54 + param_1[5]);
        *puVar2 = 0;
        puVar2[1] = 0;
        puVar2[2] = 0;
        uVar8 = param_1[5];
        uVar3 = *(uint *)(iVar11 + 0x44 + uVar8);
        iVar9 = __ftol();
        iVar10 = CONCAT13(uStack_89,CONCAT12(bStack_8a,sStack_8c));
        *(uint *)(*(int *)(iVar11 + uVar8 + 0x54) + 0x34) = uVar3 & 0xffffff | iVar9 << 0x18;
      }
      local_80 = local_80 + 1;
      iVar11 = iVar11 + 0x60;
    } while (local_80 < *param_1);
  }
  if ((param_1[0x19] != 0) && (param_1[0x19] != 0xffffffff)) {
    param_1[0x19] = 0xffffffff;
    fStack_88 = DAT_0056591c - _DAT_004c7118;
    sStack_8c = SUB42(DAT_00565918,0);
    bStack_8a = (byte)((uint)DAT_00565918 >> 0x10);
    uStack_89 = (undefined1)((uint)DAT_00565918 >> 0x18);
    fStack_68 = DAT_00565918 - _DAT_004c71dc;
    fStack_84 = DAT_00565920;
    fStack_64 = fStack_88 - _DAT_004c71dc;
    uStack_3c = 0;
    uStack_40 = 0;
    uStack_2c = 1;
    fStack_60 = DAT_00565920 - _DAT_004c71dc;
    fStack_5c = DAT_00565918 + _DAT_004c71dc;
    fStack_58 = fStack_88 + _DAT_004c71dc;
    fStack_54 = DAT_00565920 + _DAT_004c71dc;
    FUN_00477a10(0x1e,auStack_74,0);
    uVar7 = thunk_FUN_0049e5c0(s_engine_glove_004de224,1,&sStack_8c,0x44000000,0x44800000,0,0);
    thunk_FUN_0049e620(uVar7);
  }
  if (param_1[0x26] != 0xffffffff) {
    thunk_FUN_00499f90(param_1[0x26],param_1 + 7);
    fStack_88 = 0.0;
    uVar8 = *(uint *)(param_1[5] + 0x44);
    bStack_8a = (byte)(uVar8 >> 0x10);
    uStack_7c = 0;
    local_80 = (uVar8 >> 8 & 0xff) << 1;
    sStack_8c = (ushort)bStack_8a << 1;
    uStack_89 = 0;
    uVar5 = (ulonglong)bStack_8a;
    bStack_8a = 0;
    thunk_FUN_00499f20(param_1[0x26],(float)(uVar5 << 1),(float)local_80,
                       (float)((uVar8 & 0xff) << 1));
    if (param_1[0x19] == 0) {
      uVar8 = param_1[0x26];
      fVar12 = 512.0;
    }
    else {
      uVar3 = *param_1;
      uStack_7c = 0;
      sStack_8c = (short)uVar3;
      bStack_8a = (byte)(uVar3 >> 0x10);
      uStack_89 = (undefined1)(uVar3 >> 0x18);
      local_80 = uVar3 - iVar10;
      uVar8 = param_1[0x26];
      fVar12 = ((float)_DAT_004c7070 - (float)local_80 / (float)(int)uVar3) * (float)_DAT_004c71e0;
    }
    thunk_FUN_00499f60(uVar8,fVar12);
  }
  if ((iVar10 == 0) && (param_1[0x19] != 0)) {
    thunk_FUN_004790a0(param_1,1);
  }
  param_1[7] = (uint)DAT_00565918;
  param_1[8] = (uint)DAT_0056591c;
  param_1[9] = (uint)DAT_00565920;
  return;
}


