/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004017a3 thunk_FUN_004668c0
 * Signature and identifiers may be inferred. Body: 004017a3-004017a7
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_004668c0(void)

{
  float fVar1;
  float fVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iStack_70;
  uint uStack_6c;
  int iStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  undefined1 auStack_1c [28];
  
  fStack_64 = DAT_00578d24 +
              _DAT_00566c40 * (float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] +
              _DAT_00566c48 * (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3];
  fStack_60 = DAT_00578d28 + _DAT_00566c44;
  fStack_5c = DAT_00578d2c +
              (_DAT_00566c48 * (float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] -
              _DAT_00566c40 * (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3]);
  if ((((DAT_00565924 != 0) && (DAT_00566230 != 0)) &&
      (iStack_68 = thunk_FUN_00443ee0(&fStack_58,&uStack_6c,DAT_00578d1c._2_2_,&fStack_64,
                                      DAT_00565928,0x4000,1), iStack_68 != 0)) &&
     ((_DAT_005661d8 + fStack_60 < fStack_54 && (fStack_54 < _DAT_00565ff8 + fStack_60)))) {
    fStack_28 = DAT_00578d24;
    fStack_24 = DAT_00578d28;
    fStack_20 = DAT_00578d2c;
    iVar3 = thunk_FUN_00444d60(&fStack_28,auStack_1c,1,0x42480000);
    if ((iVar3 == 0) || (fStack_24 <= fStack_60 - _DAT_0056620c)) {
      _DAT_00565fd0 = _DAT_00565940 + fStack_54;
      _DAT_00565fc0 = _DAT_0056623c + fStack_54;
      fStack_4c = fStack_58;
      _DAT_00565fcc = fStack_58;
      fStack_40 = fStack_58;
      _DAT_00565fbc = fStack_58;
      fStack_44 = fStack_50;
      fStack_38 = fStack_50;
      _DAT_00565fd4 = fStack_50;
      _DAT_00565a70 = DAT_005669a8;
      _DAT_00565fc4 = fStack_50;
      _DAT_00565a74 = DAT_00565a8c;
      fStack_48 = _DAT_00565fd0;
      fStack_3c = _DAT_00565fc0;
      iVar3 = thunk_FUN_00425240(0,1,&fStack_4c,DAT_005669a8,1);
      if ((iVar3 == 0) && (iVar3 = thunk_FUN_00425240(0,1,&fStack_40,DAT_00565a8c,1), iVar3 == 0)) {
        DAT_00578d1c._2_2_ = (ushort)uStack_6c;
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
        uVar4 = (uStack_6c & 0xffff) >> 3;
        iVar5 = 0;
        iStack_70 = 0;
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
            thunk_FUN_00414ae0(&DAT_005660d0,&fStack_34,DAT_005660a4,iVar3,DAT_005660ac,iVar5,
                               (float)iStack_70 / (float)DAT_0056689c);
            iStack_70 = iStack_70 + 1;
            fStack_64 = fStack_64 - (fStack_2c * fVar1 + fStack_34 * fVar2);
            fStack_60 = fStack_30 + fStack_60;
            fStack_5c = fStack_5c - (fStack_2c * fVar2 - fStack_34 * fVar1);
          } while (iStack_70 < DAT_0056689c);
        }
        DAT_00565a78 = iStack_68;
        fVar1 = 0.25 / (float)DAT_0056689c;
        _DAT_00578da4 = (fStack_58 - fStack_64) * fVar1;
        _DAT_00578da8 = (fStack_54 - fStack_60) * fVar1;
        _DAT_00578dac = (fStack_50 - fStack_5c) * fVar1;
        return 1;
      }
    }
  }
  return 0;
}

