/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402a95 thunk_FUN_00428d60
 * Signature and identifiers may be inferred. Body: 00402a95-00402a99
 * Decompiler message: 
 */

undefined4 thunk_FUN_00428d60(undefined4 param_1)

{
  short sVar1;
  float10 fVar2;
  float10 fVar3;
  
  fVar2 = SQRT(((float10)DAT_0057d768 - (float10)DAT_00578d24) *
               ((float10)DAT_0057d768 - (float10)DAT_00578d24) +
               ((float10)DAT_0057d770 - (float10)DAT_00578d2c) *
               ((float10)DAT_0057d770 - (float10)DAT_00578d2c));
  fVar3 = (float10)fptan((float10)(-DAT_0057d774 & 0xffff) * (float10)9.58738e-05);
  fVar3 = fVar3 * fVar2;
  sVar1 = DAT_00578d1c._2_2_;
  if (DAT_0052486c == 0) {
    sVar1 = 0;
  }
  FUN_004b364e(param_1,s_Dist___6_2f__Org___6_2f__Trg___1_004cfb9c,(double)(fVar2 - (float10)28.0),
               (double)(DAT_0057d76c - DAT_00578d28),
               (double)((float10)(DAT_0057d76c - DAT_00578d28) - (fVar3 + fVar3)),
               (double)(ushort)(sVar1 + DAT_0057d774._2_2_ + 0x8000) * 0.0054931640625);
  return param_1;
}

