/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d7e reviewed_ilt_target_004ae780
 * Signature and identifiers may be inferred. Body: 00402d7e-00402d82
 * Decompiler message: 
 */

uint reviewed_ilt_target_004ae780(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = (uint)(byte)(&DAT_004dfe44)[param_1 * 4 + param_2];
  if ((&DAT_00645264)[(uint)(byte)(&DAT_004dfe44)[param_1 * 4 + param_2] * 0x44] == 0) {
    uVar1 = param_1;
  }
  return uVar1;
}

