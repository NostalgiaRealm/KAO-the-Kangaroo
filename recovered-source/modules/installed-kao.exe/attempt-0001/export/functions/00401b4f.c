/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401b4f thunk_FUN_00467550
 * Signature and identifiers may be inferred. Body: 00401b4f-00401b53
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00467550(float *param_1,uint param_2)

{
  int iVar1;
  float fVar2;
  float fVar3;
  bool bVar4;
  bool bVar5;
  float fVar6;
  int iVar7;
  float *pfVar8;
  float *pfVar9;
  float *pfVar10;
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  undefined1 auStack_40 [64];
  
  if (DAT_00565964 == 0) {
    return;
  }
  if ((((DAT_00566a34 != 0) || (0.001 < ABS(DAT_00578d24 - *param_1))) ||
      (0.001 < ABS(DAT_00578d28 - param_1[1]))) || (0.001 < ABS(DAT_00578d2c - param_1[2]))) {
    bVar4 = true;
    if (DAT_00566a34 == 0) goto LAB_004675ca;
  }
  else {
    bVar4 = false;
LAB_004675ca:
    if (DAT_00578d1c._2_2_ == param_2) {
      bVar5 = false;
      goto LAB_004675e6;
    }
  }
  bVar5 = true;
LAB_004675e6:
  if ((bVar4) || (bVar5)) {
    thunk_FUN_00466f50(auStack_40);
    fVar6 = DAT_00578d28;
    fVar2 = DAT_00578d24 + (float)(&DAT_0062ac7c)[(ushort)-DAT_00578d1c._2_2_ >> 3] * 1000.0;
    fVar3 = (float)(&DAT_00628c7c)[(ushort)-DAT_00578d1c._2_2_ >> 3] * 1000.0 + DAT_00578d2c;
    thunk_FUN_0042e030(&fStack_90,auStack_40);
    if (bVar4) {
      _DAT_005669f4 =
           fStack_90 * DAT_00578d24 + fStack_80 * DAT_00578d28 + fStack_70 * DAT_00578d2c +
           fStack_60;
      _DAT_005669f8 =
           fStack_8c * DAT_00578d24 + fStack_7c * DAT_00578d28 + fStack_6c * DAT_00578d2c +
           fStack_5c;
      _DAT_005669fc =
           fStack_88 * DAT_00578d24 + fStack_78 * DAT_00578d28 + fStack_68 * DAT_00578d2c +
           fStack_58;
    }
    _DAT_005660c4 = fStack_90 * fVar2 + fStack_80 * fVar6 + fStack_70 * fVar3 + fStack_60;
    _DAT_005660c8 = fStack_8c * fVar2 + fStack_7c * fVar6 + fStack_6c * fVar3 + fStack_5c;
    _DAT_005660cc = fStack_88 * fVar2 + fStack_78 * fVar6 + fStack_68 * fVar3 + fStack_58;
  }
  iVar1 = *(int *)(DAT_00565964 + 0x38);
  pfVar10 = (float *)((uint)*(ushort *)(DAT_00566098 + 0x12) * 0x10 + iVar1);
  iVar7 = (uint)*(ushort *)(DAT_00566098 + 0x10) * 0x10;
  fVar2 = *pfVar10 - *(float *)(iVar7 + iVar1);
  fVar3 = pfVar10[1] - *(float *)(iVar7 + 4 + iVar1);
  pfVar8 = (float *)(iVar7 + iVar1);
  pfVar9 = (float *)((uint)*(ushort *)(DAT_00566098 + 0x14) * 0x10 + iVar1);
  fStack_50 = (pfVar9[2] - pfVar8[2]) * fVar3 - (pfVar9[1] - pfVar8[1]) * (pfVar10[2] - pfVar8[2]);
  fStack_4c = (pfVar10[2] - pfVar8[2]) * (*pfVar9 - *pfVar8) - (pfVar9[2] - pfVar8[2]) * fVar2;
  fStack_48 = (pfVar9[1] - pfVar8[1]) * fVar2 - fVar3 * (*pfVar9 - *pfVar8);
  thunk_FUN_00467480(&fStack_50);
  _DAT_0056699c = fStack_4c;
  return;
}

