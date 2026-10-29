/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00499a60 FUN_00499a60
 * Signature and identifiers may be inferred. Body: 00499a60-00499b89
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00499a60(int param_1,int param_2)

{
  if (param_2 == 0) {
    DAT_00632c90 = DAT_00632c90 + 1;
  }
  else {
    DAT_00628c78 = DAT_00628c78 + 1;
  }
  if (*(float *)(param_1 + 0x28) != 0.0) {
    DAT_005cce2c = param_1;
    _DAT_005cce20 = *(float *)(param_1 + 4);
    _DAT_005cce24 = *(float *)(param_1 + 8);
    _DAT_005cce28 = *(float *)(param_1 + 0xc);
    _DAT_005cce1c = *(float *)(param_1 + 0x28);
    _DAT_005cce30 = *(float *)(param_1 + 0x28) * *(float *)(param_1 + 0x28);
    _DAT_005cce10 = _DAT_005cce20 - _DAT_005cce1c;
    _DAT_005cce04 = _DAT_005cce20 + _DAT_005cce1c;
    _DAT_005cce14 = _DAT_005cce24 - _DAT_005cce1c;
    _DAT_005cce08 = _DAT_005cce24 + _DAT_005cce1c;
    _DAT_005cce18 = _DAT_005cce28 - _DAT_005cce1c;
    _DAT_005cce0c = _DAT_005cce28 + _DAT_005cce1c;
    if (param_2 != 0) {
      FUN_00499be0(DAT_0063573c,DAT_00635738);
    }
    FUN_00499be0(DAT_00635744,DAT_00635740);
    FUN_00499be0(DAT_0063574c,DAT_00635748);
    FUN_00499be0(DAT_00635754,DAT_00635750);
  }
  return;
}

