/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004668c0 FUN_004668c0
 * Signature and identifiers may be inferred. Body: 004668c0-00466cc5
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_004668c0(void)

{
  float fVar1;
  float fVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int local_70;
  uint local_6c;
  int local_68;
  float local_64;
  float local_60;
  float local_5c;
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  undefined1 local_1c [28];
  
  local_64 = DAT_00578d24 +
             _DAT_00566c40 * (float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] +
             _DAT_00566c48 * (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3];
  local_60 = DAT_00578d28 + _DAT_00566c44;
  local_5c = DAT_00578d2c +
             (_DAT_00566c48 * (float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] -
             _DAT_00566c40 * (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3]);
  if ((((DAT_00565924 != 0) && (DAT_00566230 != 0)) &&
      (local_68 = thunk_FUN_00443ee0(&local_58,&local_6c,DAT_00578d1c._2_2_,&local_64,DAT_00565928,
                                     0x4000,1), local_68 != 0)) &&
     ((_DAT_005661d8 + local_60 < local_54 && (local_54 < _DAT_00565ff8 + local_60)))) {
    local_28 = DAT_00578d24;
    local_24 = DAT_00578d28;
    local_20 = DAT_00578d2c;
    iVar3 = thunk_FUN_00444d60(&local_28,local_1c,1,0x42480000);
    if ((iVar3 == 0) || (local_24 <= local_60 - _DAT_0056620c)) {
      _DAT_00565fd0 = _DAT_00565940 + local_54;
      _DAT_00565fc0 = _DAT_0056623c + local_54;
      local_4c = local_58;
      _DAT_00565fcc = local_58;
      local_40 = local_58;
      _DAT_00565fbc = local_58;
      local_44 = local_50;
      local_38 = local_50;
      _DAT_00565fd4 = local_50;
      _DAT_00565a70 = DAT_005669a8;
      _DAT_00565fc4 = local_50;
      _DAT_00565a74 = DAT_00565a8c;
      local_48 = _DAT_00565fd0;
      local_3c = _DAT_00565fc0;
      iVar3 = thunk_FUN_00425240(0,1,&local_4c,DAT_005669a8,1);
      if ((iVar3 == 0) && (iVar3 = thunk_FUN_00425240(0,1,&local_40,DAT_00565a8c,1), iVar3 == 0)) {
        DAT_00578d1c._2_2_ = (ushort)local_6c;
        DAT_00565924 = 0;
        _DAT_00565950 = 0x3f800000;
        DAT_00578d18 = 0;
        DAT_00566b70 = DAT_0056689c;
        if (DAT_0056689c == 0) {
          DAT_00578d0c = (undefined4)(1 % (ulonglong)(uint)(&DAT_00565d5c)[DAT_00566240]);
          DAT_00578d08 = 0;
          DAT_005660a4 = DAT_00566240;
        }
        else {
          DAT_00578d0c = 0;
        }
        DAT_005660ac = DAT_00566240;
        uVar4 = (local_6c & 0xffff) >> 3;
        iVar5 = 0;
        local_70 = 0;
        fVar1 = (float)(&DAT_00628c7c)[uVar4];
        fVar2 = (float)(&DAT_0062ac7c)[uVar4];
        DAT_00565c78 = 0;
        iVar3 = DAT_00578d08;
        _DAT_00565d48 = DAT_00565c78;
        DAT_00565fdc = DAT_00565c78;
        _DAT_00566b48 = DAT_00565c78;
        if (0 < DAT_0056689c) {
          do {
            iVar3 = iVar3 + 1;
            if ((int)(&DAT_00565d5c)[DAT_005660a4] <= iVar3) {
              iVar3 = 0;
            }
            iVar5 = iVar5 + 1;
            if ((int)(&DAT_00565d5c)[DAT_005660ac] <= iVar5) {
              iVar5 = 0;
            }
            thunk_FUN_00414ae0(&DAT_005660d0,&local_34,DAT_005660a4,iVar3,DAT_005660ac,iVar5,
                               (float)local_70 / (float)DAT_0056689c);
            local_70 = local_70 + 1;
            local_64 = local_64 - (local_2c * fVar1 + local_34 * fVar2);
            local_60 = local_30 + local_60;
            local_5c = local_5c - (local_2c * fVar2 - local_34 * fVar1);
          } while (local_70 < DAT_0056689c);
        }
        DAT_00565a78 = local_68;
        fVar1 = 0.25 / (float)DAT_0056689c;
        _DAT_00578da4 = (local_58 - local_64) * fVar1;
        _DAT_00578da8 = (local_54 - local_60) * fVar1;
        _DAT_00578dac = (local_50 - local_5c) * fVar1;
        return 1;
      }
    }
  }
  return 0;
}

