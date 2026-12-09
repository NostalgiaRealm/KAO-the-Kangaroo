/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401eb0 thunk_FUN_00468e00
 * Signature and identifiers may be inferred. Body: 00401eb0-00401eb4
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00468e00(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  int iVar8;
  short sVar9;
  short sVar10;
  float fStack_8;
  
  iVar8 = DAT_00578de0;
  iVar7 = DAT_005661c0;
  if (DAT_005661c0 == 0) {
    return;
  }
  if (DAT_004daad0 < 1) {
    return;
  }
  if ((DAT_00565914 != 5) && (DAT_005661c0 != 2)) {
    DAT_00565fdc = 0;
    _DAT_00566b48 = 0;
    DAT_00565c78 = 0;
    _DAT_00565d48 = 0;
    DAT_00578d24 = DAT_00566088 + DAT_00578d24;
    DAT_00578d28 = DAT_0056608c + DAT_00578d28;
    DAT_00578d2c = _DAT_00566090 + DAT_00578d2c;
    return;
  }
  fVar2 = _DAT_004daaf4 * 3.0;
  fVar3 = DAT_00578dc4 * DAT_0062cc7c + DAT_00578dcc * DAT_0062ac7c;
  fStack_8 = _DAT_00578dc8;
  fVar4 = DAT_00578dcc * DAT_0062cc7c - DAT_00578dc4 * DAT_0062ac7c;
  fVar1 = SQRT(fVar3 * fVar3 + _DAT_00578dc8 * _DAT_00578dc8 + fVar4 * fVar4);
  if (0.0 < fVar1) {
    fVar1 = 1.0 / fVar1;
    fVar3 = fVar3 * fVar1;
    fStack_8 = _DAT_00578dc8 * fVar1;
    fVar4 = fVar4 * fVar1;
  }
  fVar5 = _DAT_004daaf8 * _DAT_00578dd0;
  fVar6 = fVar3 * fVar5 + DAT_00578dc4 * fVar2 + 0.0;
  fVar1 = fStack_8 * fVar5 + _DAT_00578dc8 * fVar2 + 0.0;
  fVar5 = fVar4 * fVar5 + DAT_00578dcc * fVar2 + 0.0;
  fVar2 = _DAT_00578dd0 * 0.02;
  DAT_00578dc4 = fVar3 * fVar2 + DAT_00578dc4;
  _DAT_00578dc8 = fStack_8 * fVar2 + _DAT_00578dc8;
  DAT_00578dcc = fVar4 * fVar2 + DAT_00578dcc;
  if (((DAT_00578de0 != 0) && (DAT_00566c74 != 0)) &&
     (fVar1 = *(float *)(*(int *)(DAT_00578de0 + 0x19c) + 0x30c), _DAT_00566bc4 <= fVar1)) {
    fVar1 = _DAT_00566bc4;
  }
  DAT_00578d24 = DAT_00578d24 + fVar6;
  DAT_00578d28 = DAT_00578d28 + fVar1;
  DAT_00578d2c = DAT_00578d2c + fVar5;
  fpatan((float10)fVar6,(float10)fVar5);
  __ftol();
  DAT_00578d1c._2_2_ = __ftol();
  if (iVar7 != 2) {
    DAT_00578d20 = __ftol();
    return;
  }
  sVar9 = __ftol();
  sVar10 = __ftol();
  if ((int)sVar10 * (int)sVar9 < 1) {
    sVar10 = sVar10 + sVar9;
  }
  else {
    DAT_00578d20 = sVar9;
    if (sVar9 < 0) {
      if (sVar9 < sVar10) goto LAB_0046911c;
    }
    else if (sVar10 < sVar9) goto LAB_0046911c;
  }
  DAT_00578d20 = sVar10;
LAB_0046911c:
  *(undefined4 *)(iVar8 + 0x10c) = 0;
  *(undefined4 *)(DAT_00578de0 + 0x188) = 0x3f800000;
  *(undefined4 *)(DAT_00578de0 + 0x144) = 0x12;
  iVar7 = DAT_00578de0;
  *(float *)(DAT_00578de0 + 0x178) = DAT_00578d24;
  *(float *)(iVar7 + 0x17c) = DAT_00578d28;
  *(float *)(iVar7 + 0x180) = DAT_00578d2c;
  *(short *)(DAT_00578de0 + 0x148) = DAT_00578d20;
  *(undefined2 *)(DAT_00578de0 + 0x14a) = (undefined2)DAT_00578d1c;
  *(undefined2 *)(DAT_00578de0 + 0x14c) = DAT_00578d1c._2_2_;
  return;
}

