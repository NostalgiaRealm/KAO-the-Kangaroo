// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0046ba60

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_0046ba60(uint param_1)

{
  bool bVar1;
  bool bVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  ushort uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  float10 fVar13;
  float10 extraout_ST0;
  
  uVar11 = param_1;
  DAT_00578d60 = 0;
  if (DAT_005669e4 == 0) {
    DAT_00578d60 = 0;
    return param_1;
  }
  iVar6 = thunk_FUN_004a5600(6);
  sVar4 = DAT_0057d774._2_2_;
  uVar3 = DAT_00578d1c._2_2_;
  if (iVar6 == 0) {
    uVar12 = DAT_0055a7c8;
    if (DAT_0055a7c8 == 0) {
      if ((param_1 & 0x20) == 0) {
        uVar12 = -(uint)((param_1 & 0x40) != 0) & 0xfffffc18;
      }
      else {
        uVar12 = 1000;
      }
    }
    if (DAT_0055a7cc == 0) {
      if ((param_1 & 2) == 0) {
        param_1 = -(uint)((param_1 & 4) != 0) & 0xfffffc18;
      }
      else {
        param_1 = 1000;
      }
    }
    else {
      param_1 = -DAT_0055a7cc;
    }
    if (DAT_00578d64 != 0) {
      param_1 = -param_1;
    }
    if ((uVar12 == 0) && (param_1 == 0)) {
      _DAT_00578e0c = (float)uVar12;
      return uVar11;
    }
    fVar13 = (float10)(int)uVar12;
    if ((float10)_DAT_004c7828 < ABS(fVar13)) {
      DAT_00578d60 = 1;
    }
    if ((DAT_005660ac == DAT_00566244) || (DAT_005660ac == DAT_005661d4)) {
      if ((uVar12 == 0) && (param_1 == 0)) {
        bVar2 = false;
      }
      else {
        fpatan((float10)(int)-uVar12,(float10)(int)param_1);
        sVar5 = __ftol();
        uVar10 = (uint)(ushort)((-0x8000 - sVar5) - sVar4);
        uVar8 = (uint)uVar3;
        if (uVar10 < uVar8) {
          uVar9 = uVar8 - uVar10;
          if (0x8000 < uVar9) {
            uVar9 = (uVar10 - uVar8) + 0x10000;
          }
        }
        else {
          uVar9 = uVar10 - uVar8;
          if (0x8000 < uVar9) {
            uVar9 = (uVar8 - uVar10) + 0x10000;
          }
        }
        fVar13 = extraout_ST0;
        if ((ushort)uVar9 < 0x2000) {
          bVar2 = false;
        }
        else if ((ushort)uVar9 < 0x6001) {
          uVar11 = uVar11 & 0xffffff99;
          DAT_00566bb4 = 0;
          DAT_00565c70 = 0;
          DAT_00566b54 = 0;
          DAT_00566b4c = 0;
          bVar2 = true;
        }
        else {
          DAT_00565c70 = 1;
          uVar11 = uVar11 & 0xffffff9d | 4;
          DAT_00566bb4 = 0;
          DAT_00566b54 = 0;
          DAT_00566b4c = 0;
          bVar2 = true;
        }
      }
      bVar1 = true;
      if (bVar2) {
        _DAT_00578e0c = 0.0;
        return uVar11;
      }
    }
    else {
      if (((DAT_00565fdc == _DAT_004c7084) && (_DAT_00566b48 == _DAT_004c7084)) &&
         (_DAT_00565d48 == _DAT_004c7084)) {
        _DAT_00578e0c = 0.0;
        return uVar11;
      }
      bVar1 = false;
    }
    if ((uVar12 == 0) && (param_1 == 0)) {
      _DAT_00578e0c = 0.0;
      return uVar11;
    }
    fVar13 = SQRT(fVar13 * fVar13 +
                  (float10)(int)param_1 * (float10)(int)param_1 * (float10)_DAT_004c7020);
    if (fVar13 <= (float10)_DAT_004c707c) {
      _DAT_00578e0c = (float)fVar13;
    }
    else {
      _DAT_00578e0c = 1.0;
    }
    uVar7 = DAT_00578d1c._2_2_;
    if (!bVar1) {
      fpatan((float10)(int)-uVar12,(float10)(int)param_1);
      sVar5 = __ftol();
      uVar7 = (-0x8000 - sVar5) - sVar4;
      uVar12 = (uint)(short)(uVar7 - uVar3);
      uVar10 = (int)uVar12 >> 0x1f;
      uVar12 = uVar12 ^ uVar10;
      if (uVar12 != uVar10 && -1 < (int)(uVar12 - uVar10)) {
        uVar7 = __ftol();
      }
    }
    DAT_00578d1c._2_2_ = uVar7;
    DAT_00565c70 = 0;
    DAT_00566b54 = 0;
    DAT_00566b4c = 0;
    DAT_00566bb4 = 1;
    return uVar11 & 0xffffff9b | 2;
  }
  _DAT_00578e0c = 0.0;
  return param_1;
}


