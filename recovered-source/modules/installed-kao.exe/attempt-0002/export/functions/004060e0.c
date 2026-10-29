/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004060e0 reviewed_ilt_target_004060e0
 * Signature and identifiers may be inferred. Body: 004060e0-004060f6
 * Decompiler message: 
 */

uint reviewed_ilt_target_004060e0(void)

{
  uint uVar1;
  
  uVar1 = (uint)DAT_004dfa41;
  DAT_004dfa41 = (char)((uVar1 + 1) % 5);
  return (uVar1 + 1) / 5;
}

