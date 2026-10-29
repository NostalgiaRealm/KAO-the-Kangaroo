/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00467550 FUN_00467550
 * Signature and identifiers may be inferred. Body: 00467550-0046780a
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00467550(float *param_1,uint param_2)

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
  float local_90;
  float local_8c;
  float local_88;
  float local_80;
  float local_7c;
  float local_78;
  float local_70;
  float local_6c;
  float local_68;
  float local_60;
  float local_5c;
  float local_58;
  float local_50;
  float local_4c;
  float local_48;
  undefined1 local_40 [64];
  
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
    thunk_FUN_00466f50(local_40);
    fVar6 = DAT_00578d28;
    fVar2 = DAT_00578d24 + (float)(&DAT_0062ac7c)[(ushort)-DAT_00578d1c._2_2_ >> 3] * 1000.0;
    fVar3 = (float)(&DAT_00628c7c)[(ushort)-DAT_00578d1c._2_2_ >> 3] * 1000.0 + DAT_00578d2c;
    thunk_FUN_0042e030(&local_90,local_40);
    if (bVar4) {
      _DAT_005669f4 =
           local_90 * DAT_00578d24 + local_80 * DAT_00578d28 + local_70 * DAT_00578d2c + local_60;
      _DAT_005669f8 =
           local_8c * DAT_00578d24 + local_7c * DAT_00578d28 + local_6c * DAT_00578d2c + local_5c;
      _DAT_005669fc =
           local_88 * DAT_00578d24 + local_78 * DAT_00578d28 + local_68 * DAT_00578d2c + local_58;
    }
    _DAT_005660c4 = local_90 * fVar2 + local_80 * fVar6 + local_70 * fVar3 + local_60;
    _DAT_005660c8 = local_8c * fVar2 + local_7c * fVar6 + local_6c * fVar3 + local_5c;
    _DAT_005660cc = local_88 * fVar2 + local_78 * fVar6 + local_68 * fVar3 + local_58;
  }
  iVar1 = *(int *)(DAT_00565964 + 0x38);
  pfVar10 = (float *)((uint)*(ushort *)(DAT_00566098 + 0x12) * 0x10 + iVar1);
  iVar7 = (uint)*(ushort *)(DAT_00566098 + 0x10) * 0x10;
  fVar2 = *pfVar10 - *(float *)(iVar7 + iVar1);
  fVar3 = pfVar10[1] - *(float *)(iVar7 + 4 + iVar1);
  pfVar8 = (float *)(iVar7 + iVar1);
  pfVar9 = (float *)((uint)*(ushort *)(DAT_00566098 + 0x14) * 0x10 + iVar1);
  local_50 = (pfVar9[2] - pfVar8[2]) * fVar3 - (pfVar9[1] - pfVar8[1]) * (pfVar10[2] - pfVar8[2]);
  local_4c = (pfVar10[2] - pfVar8[2]) * (*pfVar9 - *pfVar8) - (pfVar9[2] - pfVar8[2]) * fVar2;
  local_48 = (pfVar9[1] - pfVar8[1]) * fVar2 - fVar3 * (*pfVar9 - *pfVar8);
  thunk_FUN_00467480(&local_50);
  _DAT_0056699c = local_4c;
  return;
}

