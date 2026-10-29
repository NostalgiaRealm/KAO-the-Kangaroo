/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040164a thunk_FUN_00429f50
 * Signature and identifiers may be inferred. Body: 0040164a-0040164e
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00429f50(float *param_1)

{
  float fVar1;
  float fVar2;
  short sVar3;
  float10 extraout_ST0;
  
  DAT_00578d5c = 0;
  fVar1 = DAT_00578d24 - *param_1;
  fVar2 = DAT_00578d2c - param_1[2];
  thunk_FUN_00426e90(s___6_2f___6_2f___6_2f__004cfcd4,(double)*param_1,(double)param_1[1],
                     (double)param_1[2]);
  DAT_00524868 = _DAT_005248fc + 16.0;
  fpatan(-(float10)fVar2,(float10)fVar1);
  sVar3 = __ftol();
  DAT_0052491c._0_2_ = 0xc000 - sVar3;
  DAT_005248d4 = DAT_0052488c;
  _DAT_005248ec = CONCAT22(DAT_005248ec_2,(ushort)DAT_0052491c);
  DAT_00524914 = DAT_0052488c;
  _DAT_00524924 = DAT_0052488c;
  DAT_0052492c._0_2_ = (ushort)DAT_0052491c;
  DAT_005248f4._0_2_ = (ushort)DAT_0052491c;
  DAT_005248dc._2_2_ = 0;
  DAT_005248e0 = 0;
  DAT_005248d0 = (float)((float10)(float)(&DAT_00628c7c)[(ushort)DAT_0052491c >> 3] * extraout_ST0 +
                        (float10)_DAT_00524888);
  DAT_00524910 = DAT_005248d0;
  _DAT_00524920 = DAT_005248d0;
  DAT_005248cc = DAT_0052488c;
  DAT_005248d8 = (float)((float10)_DAT_00524890 -
                        (float10)(float)(&DAT_0062ac7c)[(ushort)DAT_0052491c >> 3] * extraout_ST0);
  DAT_00524898 = (float)extraout_ST0;
  DAT_00524918 = DAT_005248d8;
  _DAT_00524928 = DAT_005248d8;
  return;
}

