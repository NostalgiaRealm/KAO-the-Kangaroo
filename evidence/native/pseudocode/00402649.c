// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402649

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004644c0(void)

{
  float fVar1;
  uint uVar2;
  uint uVar3;
  float10 fVar4;
  float10 fVar5;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  if (DAT_00565a6c != 0) {
    fVar1 = SQRT(_DAT_00566c64 * _DAT_00566c64 +
                 _DAT_00566c6c * _DAT_00566c6c + _DAT_00566c68 * _DAT_00566c68);
    if (_DAT_004c7084 < fVar1) {
      fVar1 = _DAT_004c707c / fVar1;
      _DAT_00566c64 = _DAT_00566c64 * fVar1;
      _DAT_00566c68 = _DAT_00566c68 * fVar1;
      _DAT_00566c6c = _DAT_00566c6c * fVar1;
    }
    _DAT_00566c64 = _DAT_00566c64 * _DAT_004c756c;
    _DAT_00566c68 = _DAT_00566c68 * _DAT_004c756c;
    _DAT_00566c6c = _DAT_00566c6c * _DAT_004c756c;
    DAT_00578d24 = DAT_00578d24 + _DAT_00566c64;
    DAT_00578d28 = _DAT_00566c68 + DAT_00578d28;
    DAT_00578d2c = DAT_00578d2c + _DAT_00566c6c;
  }
  if (DAT_00566b70 == 0) {
    fVar4 = (float10)DAT_00566b40 * (float10)_DAT_004c7140;
    uStack_8 = (float)DAT_00578d08;
    fStack_14 = (float)DAT_00578d0c;
  }
  else {
    fVar5 = (float10)DAT_00566b40 * (float10)_DAT_004c7140;
    fVar4 = ((float10)DAT_00578d18 + fVar5) / (float10)DAT_00566b70;
    uStack_8 = (float)((float10)DAT_00578d08 + fVar5);
    fStack_14 = (float)((float10)DAT_00578d0c + fVar5);
  }
  fStack_18 = (float)fVar4;
  uStack_4 = 0;
  fStack_10 = 0.0;
  if (DAT_00578d78 == 0) {
    thunk_FUN_00414910(&DAT_005660d0,&fStack_14,DAT_005660a4,uStack_8,DAT_005660ac,fStack_14,
                       fStack_18);
    fVar1 = _DAT_00565950 * (float)_DAT_004c7140;
    _DAT_00565ab4 = fStack_14;
    fStack_14 = fVar1 * fStack_14;
    _DAT_00565ab8 = fStack_10;
    _DAT_00565abc = fStack_c;
    fStack_10 = fVar1 * fStack_10;
    fVar1 = fVar1 * fStack_c;
    if (DAT_00565a6c == 0) {
      _DAT_00566c64 = 0.0;
      _DAT_00566c68 = 0.0;
      _DAT_00566c6c = 0.0;
    }
    else {
      _DAT_00566c64 =
           _DAT_00566c64 -
           ((float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] * fStack_14 +
           (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3] * fVar1);
      _DAT_00566c6c =
           _DAT_00566c6c -
           ((float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] * fVar1 -
           (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3] * fStack_14);
    }
    if ((float)_DAT_004c7280 < fStack_10) {
      DAT_00566230 = 0;
    }
    else {
      if (DAT_00566230 == 0) {
        _DAT_00565ac0 = _DAT_005661b4 + fStack_14;
        _DAT_00565ac8 = _DAT_005661a4 + fVar1;
        DAT_00565ac4 = fStack_10;
      }
      DAT_00566230 = 1;
    }
    DAT_00578d24 = DAT_00578d24 -
                   ((float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3] * fVar1 +
                   (float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] * fStack_14);
    DAT_00578d28 = DAT_00578d28 + fStack_10;
    DAT_00578d2c = DAT_00578d2c -
                   ((float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] * fVar1 -
                   (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3] * fStack_14);
    if ((DAT_0056608c <= (float)_DAT_004c77b0) && (DAT_00566198 != 0)) {
      fVar1 = SQRT(DAT_00566088 * DAT_00566088 + _DAT_00566090 * _DAT_00566090);
      DAT_00578d28 = DAT_00578d28 - fVar1;
      if ((float)_DAT_004c7650 < fVar1) {
        DAT_00578d24 = (DAT_00566088 * DAT_0056608c) / fVar1 + DAT_00578d24;
        DAT_00578d2c = (_DAT_00566090 * DAT_0056608c) / fVar1 + DAT_00578d2c;
      }
    }
    return;
  }
  uVar3 = DAT_00578d68;
  if (DAT_00578d6c <= DAT_00578d68) {
    uVar3 = (DAT_00578d68 - DAT_00578d70) % (DAT_00578d6c - DAT_00578d70) + DAT_00578d70;
  }
  uVar2 = DAT_00578d68 + 1;
  if (DAT_00578d6c <= uVar2) {
    uVar2 = (uVar2 - DAT_00578d70) % (DAT_00578d6c - DAT_00578d70) + DAT_00578d70;
  }
  uStack_8._0_2_ = (undefined2)uVar3;
  uStack_8._2_2_ = (undefined2)(uVar3 >> 0x10);
  uStack_4 = 0;
  thunk_FUN_00414910(&DAT_00565968,&fStack_14,0,(float)uVar3,0,(float)uVar2,fStack_18);
  DAT_00578d38 = DAT_00578d38 -
                 ((float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] * fStack_14 * (float)_DAT_004c7140
                 + (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3] * fStack_c * (float)_DAT_004c7140
                 );
  DAT_00578d3c = fStack_10 * (float)_DAT_004c7140 + DAT_00578d3c;
  DAT_00578d40 = DAT_00578d40 -
                 ((float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] * fStack_c * (float)_DAT_004c7140
                 - (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3] *
                   fStack_14 * (float)_DAT_004c7140);
  return;
}


