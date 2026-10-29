/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00405710 reviewed_ilt_target_00405710
 * Signature and identifiers may be inferred. Body: 00405710-00405755
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_00405710(void)

{
  ushort uVar1;
  
  uVar1 = (ushort)(DAT_0057d774._2_2_ + 0x4000U) >> 3;
  DAT_0057d770 = DAT_0057d770 - (float)(&DAT_0062ac7c)[uVar1] * _DAT_004ccd40;
  DAT_0057d768 = (float)(&DAT_00628c7c)[uVar1] * _DAT_004ccd40 + DAT_0057d768;
  return;
}

