// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004028e2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004681e0(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  
  if (DAT_005661c0 == 0) {
    if ((DAT_005669ec == 0) && (DAT_00566b70 == 0)) {
      DAT_00578d20 = 0;
      DAT_00566b70 = DAT_00565910;
      DAT_00578d1c._0_2_ = 0;
      if (DAT_00565910 == 0) {
        DAT_005660a4 = DAT_00566b84;
        DAT_00578d08 = 0;
      }
      DAT_00578d0c = (uint)(DAT_00565910 == 0);
      DAT_005660ac = DAT_00566b84;
      DAT_00565c78 = 0.0;
      DAT_00565fdc = 0.0;
      _DAT_00566b48 = 0.0;
      _DAT_00565d48 = 0.0;
      DAT_005669ec = 1;
    }
  }
  else {
    if ((DAT_005661c0 == 1) || (DAT_005661c0 == 3)) {
      if ((((DAT_005660ac != DAT_005661d0) &&
           ((DAT_005660ac != DAT_00565aa4 || (DAT_00578d0c == (&DAT_00565d5c)[DAT_005660ac] - 1))))
          && ((DAT_005660ac != DAT_00566b58 || (DAT_00578d0c == (&DAT_00565d5c)[DAT_005660ac] - 1)))
          ) && (DAT_005660ac != DAT_00565ffc)) {
        DAT_00578dc4 = DAT_00566088 + DAT_00566088;
        DAT_00566b70 = 0;
        DAT_00578d18 = 0;
        DAT_005660a4 = DAT_005661d0;
        DAT_00578d08 = 0;
        DAT_005660ac = DAT_005661d0;
        DAT_00578d0c = 1;
        DAT_00578dcc = _DAT_00566090 + _DAT_00566090;
        _DAT_00578dd0 = 0.0;
        _DAT_00578dd4 = 0.0;
        _DAT_00578dc8 = 0.0;
        DAT_00578d20 = 0;
        DAT_00578d1c._0_2_ = 0;
        DAT_005669ec = 0;
        _DAT_00565d48 = (float)_DAT_00566bbc;
        DAT_00565c78 = 0.0;
        DAT_00565fdc = DAT_00566b60 * (float)_DAT_004c7108;
        _DAT_00566b48 = DAT_00565fe8 * (float)_DAT_004c7108;
      }
    }
    else {
      if (DAT_005669ec != 0) {
        DAT_00566b70 = 0;
        DAT_00578d18 = 0;
        DAT_00578ddc = 0;
        DAT_00565aa8 = 0;
        DAT_005669cc = 0;
      }
      thunk_FUN_00467ce0(DAT_005669ec);
      bVar4 = false;
      if ((DAT_00565a80 != 0 || DAT_00566bc8 != 0) || DAT_00566bc0 != 0) {
        uVar8 = 0;
        if (DAT_00635758 != 0) {
          iVar7 = 0;
          iVar6 = DAT_0063575c;
          do {
            if (((*(byte *)(iVar7 + 0x40 + iVar6) & 0x20) != 0) &&
               (iVar5 = thunk_FUN_004a61d0(&DAT_00578d24,iVar7 + 0x20 + iVar6,iVar7 + 0x2c + iVar6),
               iVar6 = DAT_0063575c, iVar5 != 0)) {
              bVar4 = true;
              goto LAB_0046829a;
            }
            uVar8 = uVar8 + 1;
            iVar7 = iVar7 + 0x4c;
          } while (uVar8 < DAT_00635758);
        }
        bVar4 = false;
LAB_0046829a:
        bVar4 = !bVar4;
      }
      thunk_FUN_0042c3f0(*(undefined4 *)(DAT_00578de0 + 0x19c),DAT_00566a74,DAT_00566a3c,
                         DAT_00566bb4,DAT_00565c70,DAT_00566c74 < 4,DAT_00565914 == 2,bVar4);
      if (DAT_005669ec != 0) {
        _DAT_00578dd0 = 0.0;
        _DAT_00578dd4 = 0.0;
        DAT_00578d20 = 0;
        DAT_00578d1c._0_2_ = 0;
        DAT_005669ec = 0;
        iVar6 = *(int *)(DAT_00578de0 + 0x19c);
        DAT_00565c78 = DAT_00566a24 * *(float *)(iVar6 + 0x340);
        _DAT_00565d48 = (float)_DAT_00566bbc * *(float *)(iVar6 + 0x33c);
        DAT_00565fdc = DAT_00566b60 * *(float *)(iVar6 + 0x344);
        _DAT_00566b48 = DAT_00565fe8 * *(float *)(iVar6 + 0x348);
      }
    }
    _DAT_00578dd0 = _DAT_00578dd0 * (float)_DAT_004c7230;
    if ((DAT_00566b4c == 0) && (DAT_00566a74 == 0)) {
      iVar6 = 0;
    }
    else {
      iVar6 = 1;
    }
    if ((DAT_00566b54 == 0) && (DAT_00566a3c == 0)) {
      iVar7 = 0;
    }
    else {
      iVar7 = 1;
    }
    if (iVar6 != iVar7) {
      if (iVar6 == 0) {
        _DAT_00578dd0 = _DAT_00578dd0 - (float)_DAT_004c7470;
      }
      else {
        _DAT_00578dd0 = _DAT_00578dd0 + (float)_DAT_004c7470;
      }
      if (DAT_004daaf0 < ABS(_DAT_00578dd0)) {
        if ((float)_DAT_004c7280 <= _DAT_00578dd0) {
          _DAT_00578dd0 = DAT_004daaf0;
        }
        else {
          _DAT_00578dd0 = -DAT_004daaf0;
        }
      }
    }
    _DAT_00578dd4 = _DAT_00578dd4 * (float)_DAT_004c7230;
    if (DAT_00566b54 != DAT_00566b4c) {
      if (DAT_00566b4c == 0) {
        _DAT_00578dd4 = _DAT_00578dd4 - (float)_DAT_004c7470;
      }
      else {
        _DAT_00578dd4 = _DAT_00578dd4 + (float)_DAT_004c7470;
      }
      if (_DAT_00578dd4 <= (float)_DAT_004c7070) {
        if (_DAT_00578dd4 < (float)_DAT_004c77c0) {
          _DAT_00578dd4 = -1.0;
        }
      }
      else {
        _DAT_00578dd4 = 1.0;
      }
    }
    fVar1 = _DAT_004c7804;
    if (DAT_00566bb4 != DAT_00565c70) {
      if (DAT_00566bb4 == 0) {
        fVar1 = (float)_DAT_004c77f8 / (_DAT_004daafc + (float)_DAT_004c7070);
      }
      else {
        fVar1 = (_DAT_004daafc + (float)_DAT_004c7070) * (float)_DAT_004c77f8;
      }
    }
    if (DAT_005661c0 == 2) {
      fVar2 = DAT_00578dc4 - (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3] * (float)_DAT_004c7470;
      fVar3 = DAT_00578dcc - (float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] * (float)_DAT_004c7470;
    }
    else {
      fVar2 = SQRT(DAT_00566088 * DAT_00566088 + _DAT_00566090 * _DAT_00566090);
      fVar3 = fVar2;
      if (((float)_DAT_004c7668 < fVar2) && (fVar3 = _DAT_004c707c, fVar2 < (float)_DAT_004c77e8)) {
        fVar3 = (float)_DAT_004c77e8 / fVar2;
      }
      fVar2 = DAT_00566088 * fVar3 * (float)_DAT_004c73b8 + DAT_00578dc4;
      fVar3 = _DAT_00566090 * fVar3 * (float)_DAT_004c73b8 + DAT_00578dcc;
    }
    DAT_00578dc4 = fVar2 * fVar1;
    _DAT_00578dc8 = _DAT_00578dc8 * fVar1;
    DAT_00578dcc = fVar3 * fVar1;
    fVar1 = SQRT(_DAT_00578dc8 * _DAT_00578dc8 +
                 DAT_00578dc4 * DAT_00578dc4 + DAT_00578dcc * DAT_00578dcc);
    if (fVar1 < (float)_DAT_004c7470) {
      _DAT_00578dc8 = 0.0;
      DAT_00578dc4 = 0.0 - (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3];
      DAT_00578dcc = 0.0 - (float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3];
      return;
    }
    fVar2 = _DAT_004daae8;
    if ((fVar1 < _DAT_004daae8) || (fVar2 = _DAT_004daaec, _DAT_004daaec < fVar1)) {
      fVar2 = fVar2 / fVar1;
      DAT_00578dc4 = DAT_00578dc4 * fVar2;
      _DAT_00578dc8 = _DAT_00578dc8 * fVar2;
      DAT_00578dcc = DAT_00578dcc * fVar2;
      return;
    }
  }
  return;
}


