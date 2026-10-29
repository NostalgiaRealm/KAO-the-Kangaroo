/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040307b thunk_FUN_00495230
 * Signature and identifiers may be inferred. Body: 0040307b-0040307f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00495230(uint param_1,uint param_2,int param_3,uint param_4)

{
  float10 fVar1;
  float10 fVar2;
  
  _DAT_005b45b8 = (float)param_1;
  _DAT_005b45a8 = _DAT_005b45b8 * 0.5;
  _DAT_004de830 = (short)param_4;
  _DAT_005b45b0 = 0;
  _DAT_005b45b4 = 0;
  _DAT_005b45c0 = 1.0;
  _DAT_005b45bc = (float)param_2;
  _DAT_005b45c4 = 1.25;
  _DAT_005b45ac = _DAT_005b45bc * 0.5;
  _DAT_005b45a4 = _DAT_005b45bc * 0.625;
  _DAT_005b45a0 = _DAT_005b45a8;
  if (_DAT_004de830 != 0) {
    fVar1 = (float10)fptan((float10)(param_4 >> 1 & 0x7fff) * (float10)9.58738e-05);
    fVar2 = (float10)param_1 / (fVar1 + fVar1);
    _DAT_005b45a0 = (float)fVar2;
    _DAT_005b45a4 = (float)fVar2;
    _DAT_005b45c0 = (float)fVar1;
    _DAT_005b45c4 = (float)fVar1;
  }
  DAT_00628c74 = param_2;
  DAT_00632c88 = param_1;
  _DAT_00632c8c = param_1 * param_3 >> 3;
  DAT_00632c98 = param_3;
  thunk_FUN_00472040(param_4);
  return;
}

