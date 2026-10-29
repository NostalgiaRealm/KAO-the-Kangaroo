/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004589f0 reviewed_ilt_target_004589f0
 * Signature and identifiers may be inferred. Body: 004589f0-00458a37
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_004589f0(void)

{
  if (DAT_0055ac6c == 0) {
    return 0;
  }
  DAT_0055ac30 = DAT_0055ac30 + -1;
  (*(code *)PTR_thunk_FUN_0045a180_004d5d90)
            (*(undefined4 *)(DAT_0055ac6c + 0x10),*(undefined4 *)(DAT_0055ac6c + 0x14),DAT_0055ac34,
             DAT_0055ac30);
  if (DAT_0055ac30 == 0) {
    DAT_0055ac6c = 0;
  }
  return 1;
}

