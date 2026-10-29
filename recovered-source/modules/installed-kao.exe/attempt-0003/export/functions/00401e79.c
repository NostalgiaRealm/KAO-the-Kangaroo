/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401e79 thunk_FUN_00465740
 * Signature and identifiers may be inferred. Body: 00401e79-00401e7d
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00465740(byte param_1)

{
  int iVar1;
  
  if (DAT_005669e4 != 0) {
    _DAT_005669f0 = 0;
    _DAT_005661b4 = 0.0;
    _DAT_005661a4 = DAT_00565fdc * _DAT_00578e0c;
    return;
  }
  _DAT_005669f0 = 0;
  _DAT_005661b4 = 0.0;
  _DAT_005661a4 = 0.0;
  if (DAT_0055a7c8 == 0) {
    if ((param_1 & 0x40) != 0) {
      _DAT_005669f0 = __ftol();
    }
    if ((param_1 & 0x20) != 0) {
      _DAT_005669f0 = __ftol();
    }
  }
  else {
    _DAT_005669f0 = __ftol();
  }
  if (DAT_005661c0 == 2) {
    iVar1 = *(int *)(*(int *)(DAT_00578de0 + 0x19c) + 0x318);
    if ((param_1 & 0x40) != 0) {
      _DAT_005669f0 = _DAT_005669f0 - iVar1;
    }
    if ((param_1 & 0x20) != 0) {
      _DAT_005669f0 = _DAT_005669f0 + iVar1;
    }
    iVar1 = *(int *)(*(int *)(DAT_00578de0 + 0x19c) + 0x310);
    if ((param_1 & 0x10) != 0) {
      _DAT_005669f0 = _DAT_005669f0 - iVar1;
    }
    if ((param_1 & 8) != 0) {
      _DAT_005669f0 = _DAT_005669f0 + iVar1;
    }
  }
  if ((*(byte *)((int)&DAT_00578c98 + DAT_005660a4) & 0x20) == 0) {
    if ((param_1 & 2) != 0) {
      _DAT_005661a4 = DAT_00565fdc;
    }
    if ((param_1 & 4) != 0) {
      _DAT_005661a4 = _DAT_005661a4 - _DAT_00566b48;
    }
  }
  else {
    _DAT_005661a4 =
         (float)DAT_00578d9c * 0.0625 * DAT_00565fdc - (float)DAT_00578d98 * 0.0625 * _DAT_00566b48;
  }
  if ((param_1 & 8) != 0) {
    _DAT_005661b4 = DAT_00565c78;
  }
  if ((param_1 & 0x10) != 0) {
    _DAT_005661b4 = _DAT_005661b4 - DAT_00565c78;
  }
  if (_DAT_00565d48 < 0.0) {
    if ((param_1 & 2) != 0) {
      _DAT_005669f0 = -_DAT_005669f0;
      return;
    }
    _DAT_005669f0 = 0;
  }
  return;
}

