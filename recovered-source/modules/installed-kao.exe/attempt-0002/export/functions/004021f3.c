/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004021f3 reviewed_ilt_target_0046a440
 * Signature and identifiers may be inferred. Body: 004021f3-004021f7
 * Decompiler message: 
 */

void reviewed_ilt_target_0046a440(void)

{
  if (((*(byte *)((int)&DAT_00578c98 + DAT_005660ac) & 0x40) != 0) &&
     (1 < (int)(&DAT_00565d5c)[DAT_005660ac])) {
    DAT_00578d1c._2_2_ =
         DAT_00578d1c._2_2_ + (short)(0x8000 / (longlong)((&DAT_00565d5c)[DAT_005660ac] * 4 + -4));
  }
  return;
}

