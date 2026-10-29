/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004671c0 FUN_004671c0
 * Signature and identifiers may be inferred. Body: 004671c0-004673ea
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004671c0(void)

{
  int iVar1;
  float *pfVar2;
  int iVar3;
  float *pfVar4;
  float10 fVar5;
  float local_74;
  float local_70;
  float local_6c;
  float local_68;
  float local_64;
  float local_60;
  float local_5c [2];
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  float local_30;
  float local_2c;
  float local_28;
  float local_20;
  float local_1c;
  float local_18;
  float local_10;
  float local_c;
  float local_8;
  
  if (DAT_00565964 != 0) {
    iVar1 = *(int *)(DAT_00565964 + 0x38);
    pfVar2 = (float *)((uint)*(ushort *)(DAT_00566098 + 0x12) * 0x10 + iVar1);
    iVar3 = (uint)*(ushort *)(DAT_00566098 + 0x10) * 0x10;
    local_74 = *pfVar2 - *(float *)(iVar3 + iVar1);
    pfVar4 = (float *)(iVar3 + iVar1);
    local_70 = pfVar2[1] - pfVar4[1];
    local_6c = pfVar2[2] - pfVar4[2];
    thunk_FUN_00428020(local_5c,(uint)*(ushort *)(DAT_00566098 + 0x14) * 0x10 + iVar1,pfVar4);
    thunk_FUN_00467500(&local_50,&local_74,local_5c);
    thunk_FUN_00467480(&local_50);
    local_44 = -(local_48 * pfVar4[2] + local_4c * pfVar4[1] + local_50 * *pfVar4);
    if (_DAT_0056699c * local_4c <= 0.0) {
      DAT_00565964 = 0;
      return;
    }
    thunk_FUN_00466f50(&local_40);
    local_74 = local_40 * _DAT_005669f4 + local_30 * _DAT_005669f8 + local_20 * _DAT_005669fc +
               local_10;
    local_70 = local_3c * _DAT_005669f4 + local_2c * _DAT_005669f8 + local_1c * _DAT_005669fc +
               local_c;
    local_6c = local_38 * _DAT_005669f4 + local_28 * _DAT_005669f8 + local_18 * _DAT_005669fc +
               local_8;
    local_5c[0] = _DAT_005660c4 * local_40 + local_30 * _DAT_005660c8 + local_20 * _DAT_005660cc +
                  local_10;
    local_54 = local_38 * _DAT_005660c4 + local_28 * _DAT_005660c8 + local_18 * _DAT_005660cc +
               local_8;
    local_68 = local_74 - DAT_00578d24;
    local_64 = local_70 - DAT_00578d28;
    local_60 = local_6c - DAT_00578d2c;
    fVar5 = (float10)thunk_FUN_0040b190(&local_68);
    if (fVar5 <= (float10)_DAT_0056593c) {
      fpatan((float10)local_54 - (float10)local_6c,(float10)local_5c[0] - (float10)local_74);
      DAT_00578d24 = local_74;
      DAT_00578d28 = local_70;
      DAT_00578d2c = local_6c;
      DAT_00578d1c._2_2_ = __ftol();
    }
  }
  return;
}

