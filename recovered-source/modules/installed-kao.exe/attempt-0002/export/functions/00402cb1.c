/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402cb1 thunk_FUN_004262b0
 * Signature and identifiers may be inferred. Body: 00402cb1-00402cb5
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004262b0(void)

{
  float fVar1;
  undefined2 uVar2;
  float10 fVar3;
  float10 fVar4;
  
  _DAT_00524820 = DAT_00578d24;
  fVar1 = (float)DAT_00524930 / (float)DAT_004cf688;
  _DAT_00524828 = DAT_00578d2c;
  _DAT_00524824 = _DAT_0055acf4 + DAT_00578d28;
  DAT_0057d768 = (DAT_00578d24 - _DAT_00524920) * fVar1 + _DAT_00524920;
  DAT_0057d76c = (_DAT_00524824 - _DAT_00524924) * fVar1 + _DAT_00524924;
  DAT_0057d770 = (DAT_00578d2c - _DAT_00524928) * fVar1 + _DAT_00524928;
  fVar3 = ((float10)_DAT_00524920 - (float10)DAT_005248c0) +
          ((float10)_DAT_00524920 - (float10)DAT_005248c0);
  fVar4 = (float10)(_DAT_00524928 - DAT_005248c8) + (float10)(_DAT_00524928 - DAT_005248c8);
  fpatan((float10)(_DAT_00524924 - DAT_005248c4),SQRT(fVar3 * fVar3 + fVar4 * fVar4));
  uVar2 = __ftol(DAT_00578d24,_DAT_00524924 - DAT_005248c4,(float)fVar4);
  DAT_0057d774._0_2_ = __ftol(uVar2);
  DAT_0057d774._2_2_ = __ftol(DAT_0052492c & 0xffff);
  DAT_0057d778 = 0;
  return;
}

