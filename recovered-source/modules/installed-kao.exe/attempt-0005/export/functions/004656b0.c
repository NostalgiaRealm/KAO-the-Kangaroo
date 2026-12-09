/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004656b0 reviewed_ilt_target_004656b0
 * Signature and identifiers may be inferred. Body: 004656b0-0046571f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_004656b0(void)

{
  ushort uVar1;
  
  DAT_00578d1c._2_2_ = DAT_00578d1c._2_2_ + _DAT_005669f0;
  uVar1 = DAT_00578d1c._2_2_ >> 3;
  DAT_00578d24 = DAT_00578d24 -
                 ((float)(&DAT_00628c7c)[uVar1] * _DAT_005661a4 +
                 (float)(&DAT_0062ac7c)[uVar1] * _DAT_005661b4);
  DAT_00578d2c = DAT_00578d2c -
                 ((float)(&DAT_0062ac7c)[uVar1] * _DAT_005661a4 -
                 (float)(&DAT_00628c7c)[uVar1] * _DAT_005661b4);
  return;
}

