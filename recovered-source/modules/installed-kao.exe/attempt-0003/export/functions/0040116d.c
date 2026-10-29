/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040116d reviewed_ilt_target_004266d0
 * Signature and identifiers may be inferred. Body: 0040116d-00401171
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_004266d0(void)

{
  short sVar1;
  uint uVar2;
  
  if (DAT_00524864 - _DAT_00524834 <= 0.0) {
    if ((DAT_00524864 - _DAT_00524834 < 0.0) &&
       (_DAT_00524834 = _DAT_00524834 - 4.0, _DAT_00524834 < DAT_00524864)) {
      _DAT_00524834 = DAT_00524864;
    }
  }
  else {
    _DAT_00524834 = _DAT_00524834 + 4.0;
    if (DAT_00524864 < _DAT_00524834) {
      _DAT_00524834 = DAT_00524864;
    }
  }
  if (DAT_00524830 - _DAT_005248f8 <= 0.0) {
    if ((DAT_00524830 - _DAT_005248f8 < 0.0) &&
       (_DAT_005248f8 = _DAT_005248f8 - 4.0, _DAT_005248f8 < DAT_00524830)) {
      _DAT_005248f8 = DAT_00524830;
    }
  }
  else {
    _DAT_005248f8 = _DAT_005248f8 + 4.0;
    if (DAT_00524830 < _DAT_005248f8) {
      _DAT_005248f8 = DAT_00524830;
    }
  }
  if (DAT_0052489c - _DAT_005248fc <= 0.0) {
    if ((DAT_0052489c - _DAT_005248fc < 0.0) &&
       (_DAT_005248fc = _DAT_005248fc - 4.0, _DAT_005248fc < DAT_0052489c)) {
      _DAT_005248fc = DAT_0052489c;
    }
  }
  else {
    _DAT_005248fc = _DAT_005248fc + 4.0;
    if (DAT_0052489c < _DAT_005248fc) {
      _DAT_005248fc = DAT_0052489c;
    }
  }
  sVar1 = (short)_DAT_005248e0 - DAT_005248dc._2_2_;
  uVar2 = (int)sVar1 >> 0x1f;
  if (((int)sVar1 ^ uVar2) - uVar2 < 0x101) {
    DAT_005248dc._2_2_ = (short)_DAT_005248e0;
    return;
  }
  if (0 < sVar1) {
    DAT_005248dc._2_2_ = DAT_005248dc._2_2_ + 0x100;
    return;
  }
  if (sVar1 < 0) {
    DAT_005248dc._2_2_ = DAT_005248dc._2_2_ + -0x100;
  }
  return;
}

