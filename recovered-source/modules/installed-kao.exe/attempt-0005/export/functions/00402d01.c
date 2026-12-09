/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d01 thunk_FUN_00464b90
 * Signature and identifiers may be inferred. Body: 00402d01-00402d05
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint thunk_FUN_00464b90(uint param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  uint uStack_4;
  
  uVar4 = (&DAT_00565d5c)[DAT_005660ac];
  if ((DAT_005660ac == DAT_00565ffc) && (DAT_00578d0c == uVar4 - 1)) {
    return uVar4;
  }
  if (DAT_00566b70 == 0) {
    DAT_00578d08 = DAT_00578d08 + 1;
    if ((uint)(&DAT_00565d5c)[DAT_005660a4] <= DAT_00578d08) {
      DAT_00578d08 = 0;
      uVar3 = (uint)*(byte *)((int)&DAT_0056624c +
                             DAT_00565914 + *(char *)((int)&DAT_00566bcc + DAT_005660ac) * 0x10);
      if ((uVar3 == DAT_005660a8) && (DAT_00565ab0 != 0)) {
        DAT_00566b70 = 2;
        DAT_005660ac = DAT_005669e8;
        uVar3 = DAT_005660a4;
      }
      else if ((-1 < DAT_0056592c) &&
              ((((DAT_00565a98 == 0 && (iVar2 = thunk_FUN_0042a0e0(), iVar2 == 0)) &&
                (DAT_0056592c = DAT_0056592c + 1, DAT_0056592c == DAT_005668b4)) &&
               (0 < (int)DAT_00566a20)))) {
        DAT_00566b70 = DAT_00566bac;
        uVar3 = thunk_FUN_004991b0();
        DAT_0056592c = 0;
        DAT_005660ac = (uint)*(byte *)((int)&DAT_0056624c +
                                      DAT_00565914 +
                                      (&DAT_005668c8)[(uVar3 % DAT_00566a20) * 3] * 0x10);
        uVar3 = thunk_FUN_004991b0();
        DAT_005668b4 = uVar3 % ((DAT_00578d04 - DAT_00569c84) + 1U) + DAT_00569c84;
        uVar3 = DAT_005660a4;
      }
      if (uVar3 != DAT_005660a4) {
        DAT_005660ac = uVar3;
        DAT_00566b70 = DAT_00566190;
      }
    }
  }
  else {
    DAT_00578d18 = DAT_00578d18 + 1;
    if (DAT_00566b70 == DAT_00578d18) {
      DAT_00566b70 = 0;
      _DAT_00565950 = 0x3f800000;
      DAT_00578d18 = 0;
      DAT_005660a4 = DAT_005660ac;
      DAT_00578d08 = DAT_00578d0c;
    }
    else {
      DAT_00578d08 = DAT_00578d08 + 1;
      if ((uint)(&DAT_00565d5c)[DAT_005660a4] <= DAT_00578d08) {
        DAT_00578d08 = 0;
      }
    }
  }
  DAT_00578d0c = DAT_00578d0c + 1;
  if (uVar4 <= DAT_00578d0c) {
    DAT_00578d0c = 0;
  }
  if ((DAT_00565c64 != 0) && (DAT_005660ac != DAT_00565ffc)) {
    DAT_00565924 = 0;
    _DAT_00565950 = 0;
    _DAT_00565d48 = 0.0;
    _DAT_00566b48 = 0.0;
    DAT_00565fdc = 0.0;
    DAT_00565c78 = 0.0;
    DAT_00578d18 = 0;
    DAT_005660ac = DAT_00565ffc;
    DAT_00566b70 = DAT_00565a28;
    if (DAT_00565a28 == 0) {
      DAT_00578d0c = (uint)(1 % (ulonglong)(uint)(&DAT_00565d5c)[DAT_00565ffc]);
      DAT_00578d08 = 0;
      uVar4 = (uint)(1 / (ulonglong)(uint)(&DAT_00565d5c)[DAT_00565ffc]);
      DAT_005660a4 = DAT_00565ffc;
    }
    else {
      DAT_00578d0c = 0;
      uVar4 = DAT_00565a28;
    }
  }
  if (DAT_00565c64 != 0) {
    return uVar4;
  }
  if (DAT_005669d0 != 0) {
    DAT_00565924 = 1;
    DAT_00578d0c = (uint)(1 % (ulonglong)(uint)(&DAT_00565d5c)[DAT_005661bc]);
    _DAT_00565d48 = (float)_DAT_00566bbc;
    _DAT_00565950 = 0x3f800000;
    DAT_00578d18 = 0;
    DAT_00566b70 = 0;
    DAT_00578d08 = 0;
    DAT_00565c78 = DAT_00566a24;
    DAT_00565fdc = DAT_00566b60;
    DAT_005660a4 = DAT_005661bc;
    DAT_005660ac = DAT_005661bc;
    _DAT_00566b48 = DAT_00565fe8;
  }
  if (DAT_00565aac == 0) {
    if (DAT_005660ac != DAT_00566244) goto LAB_00464ff9;
    DAT_00565924 = 1;
    DAT_005660ac = DAT_00565fe0;
    if (DAT_00565fe4 == 0) {
LAB_00464fc9:
      DAT_00578d08 = 0;
      DAT_00578d0c = (uint)(1 % (ulonglong)(uint)(&DAT_00565d5c)[DAT_005660ac]);
      DAT_005660a4 = DAT_005660ac;
    }
    else {
      DAT_00578d0c = 0;
    }
  }
  else {
    if (DAT_00566a04 == 0) goto LAB_00464ff9;
    DAT_00565924 = 0;
    DAT_005660ac = DAT_00566244;
    if (DAT_00565fe4 == 0) goto LAB_00464fc9;
    DAT_00578d0c = 0;
  }
  DAT_00578d18 = 0;
  _DAT_00566b48 = 0.0;
  DAT_00566a04 = 0;
  DAT_00565fdc = 0.0;
  _DAT_00565d48 = 0.0;
  DAT_00565c78 = 0.0;
  _DAT_00565950 = 0x3f800000;
  DAT_00566b70 = DAT_00565fe4;
LAB_00464ff9:
  if ((DAT_00578dfc != 0) && (DAT_005660ac != DAT_0056595c)) {
    DAT_00565924 = 0;
    _DAT_00565950 = 0;
    _DAT_00565d48 = 0.0;
    _DAT_00566b48 = 0.0;
    DAT_00565fdc = 0.0;
    DAT_00565c78 = 0.0;
    DAT_00578d18 = 0;
    DAT_00566b70 = 4;
    DAT_00578d0c = 0;
    DAT_00578dfc = 0;
    DAT_005660ac = DAT_0056595c;
  }
  if (((DAT_00566014 != 0) && (DAT_005660ac != DAT_00565aa4)) && (DAT_005660ac != DAT_00566b58)) {
    DAT_005660ac = DAT_00565aa4;
    if (DAT_00566014 != 1) {
      DAT_005660ac = DAT_00566b58;
    }
    DAT_00565924 = 0;
    _DAT_00565950 = 0;
    _DAT_00565d48 = 0.0;
    _DAT_00566b48 = 0.0;
    DAT_00565fdc = 0.0;
    DAT_00565c78 = 0.0;
    DAT_00578d18 = 0;
    if (DAT_00566a38 == 0) {
      DAT_00578d0c = (uint)(1 % (ulonglong)(uint)(&DAT_00565d5c)[DAT_005660ac]);
      DAT_00578d08 = 0;
      DAT_005660a4 = DAT_005660ac;
    }
    else {
      DAT_00578d0c = 0;
    }
    DAT_00566014 = 0;
    DAT_00565aac = 0;
    DAT_00566b70 = DAT_00566a38;
  }
  if (DAT_005660c0 != 1) {
    uVar4 = DAT_005660c0;
    if ((DAT_005660c0 == 2) || (uStack_4 = 0, uVar4 = DAT_00565a68, (int)DAT_00565a68 < 1)) {
      return uVar4;
    }
    puVar5 = &DAT_00569cb4;
    DAT_00565c64 = 0;
    uVar4 = DAT_005660ac;
    uVar3 = DAT_005660a4;
    do {
      uVar1 = *puVar5;
      if (((((uVar1 == uVar3) || (uVar1 == 0xffffffff)) &&
           ((uVar6 = puVar5[-6], uVar6 == DAT_00578d08 ||
            ((uVar6 == 0xffffffff || (uVar6 == 0xfffffffd)))))) ||
          ((uVar1 == (int)*(char *)((int)&DAT_00566bcc + uVar3) &&
           ((uVar3 != puVar5[1] &&
            ((uVar6 = puVar5[-6], uVar6 == 0xffffffff ||
             (uVar6 == (uint)(((longlong)(int)(&DAT_00565d5c)[*(char *)((int)&DAT_00566bcc + uVar3)]
                               * (longlong)(int)DAT_00578d08 & 0xffffffffU) /
                             (ulonglong)(uint)(&DAT_00565d5c)[uVar3]))))))))) &&
         (((puVar5[-2] & param_1) == puVar5[-2] &&
          (((~param_1 & puVar5[-1]) == puVar5[-1] && ((DAT_00566b70 == 0 || ((int)puVar5[-3] < 0))))
          )))) {
        _DAT_00565d48 = (float)_DAT_00566bbc * (float)puVar5[5];
        DAT_00578d18 = 0;
        DAT_00566b70 = ((int)puVar5[-3] < 0) - 1 & puVar5[-3];
        _DAT_00566b48 = DAT_00565fe8 * (float)puVar5[3];
        DAT_00565fdc = DAT_00566b60 * (float)puVar5[2];
        DAT_005660ac = (uint)*(byte *)((int)&DAT_0056624c + DAT_00565914 + puVar5[1] * 0x10);
        DAT_00565924 = puVar5[7];
        DAT_00565c78 = DAT_00566a24 * (float)puVar5[4];
        if (uVar6 == 0xfffffffd) {
          DAT_00578d0c = (uint)(((longlong)(int)(&DAT_00565d5c)[uVar4] * (longlong)(int)DAT_00578d08
                                & 0xffffffffU) / (ulonglong)(uint)(&DAT_00565d5c)[DAT_005660ac]);
        }
        else {
          DAT_00578d0c = puVar5[-4];
        }
        if ((DAT_005660ac == DAT_005660a8) && (DAT_00565ab0 != 0)) {
          DAT_005660ac = DAT_005669e8;
          DAT_00578d0c = ((&DAT_00565d5c)[DAT_005669e8] * DAT_00578d0c) /
                         (uint)(&DAT_00565d5c)[DAT_005660a8];
        }
        if (DAT_005660ac == DAT_00565fe0) {
          DAT_0056592c = 0;
          uVar4 = thunk_FUN_004991b0();
          DAT_005668b4 = uVar4 % ((DAT_00578d04 - DAT_00569c84) + 1U) + DAT_00569c84;
        }
        else {
          DAT_0056592c = -1;
        }
        uVar1 = DAT_00578d0c;
        if (DAT_00566b70 != 0) {
          _DAT_00565950 = puVar5[6];
          return puVar5[6];
        }
        DAT_00578d0c = DAT_00578d0c + 1;
        if ((uint)(&DAT_00565d5c)[DAT_005660ac] <= DAT_00578d0c) {
          DAT_00578d0c = 0;
        }
        _DAT_00565950 = 0x3f800000;
        uVar4 = DAT_005660ac;
        uVar3 = DAT_005660ac;
        DAT_005660a4 = DAT_005660ac;
        DAT_00578d08 = uVar1;
      }
      uStack_4 = uStack_4 + 1;
      puVar5 = puVar5 + 0xf;
      if ((int)DAT_00565a68 <= (int)uStack_4) {
        return uStack_4;
      }
    } while( true );
  }
  DAT_005660c0 = 2;
  DAT_00566b70 = DAT_00566a14;
  if (DAT_00566a14 == 0) {
    uVar4 = (uint)(1 / (longlong)(int)(&DAT_00565d5c)[DAT_005658fc]);
    DAT_00578d0c = (uint)(1 % (longlong)(int)(&DAT_00565d5c)[DAT_005658fc]);
    DAT_00578d08 = 0;
    DAT_005660a4 = DAT_005658fc;
  }
  else {
    DAT_00578d0c = 0;
    uVar4 = DAT_00566a14;
  }
  DAT_00565924 = 0;
  DAT_005660ac = DAT_005658fc;
  _DAT_00565d48 = 0.0;
  _DAT_00566b48 = 0.0;
  DAT_00565fdc = 0.0;
  DAT_00565c78 = 0.0;
  return uVar4;
}

