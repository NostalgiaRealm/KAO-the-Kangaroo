/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401c3f reviewed_ilt_target_00430360
 * Signature and identifiers may be inferred. Body: 00401c3f-00401c43
 * Decompiler message: 
 */

void reviewed_ilt_target_00430360(void)

{
  uint uVar1;
  
  DAT_0052621c = thunk_FUN_0049a380(DAT_0063578c * 4,0x1fa,
                                    s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  uVar1 = 0;
  if (DAT_0063578c != 0) {
    do {
      uVar1 = uVar1 + 1;
      *(undefined4 *)(DAT_0052621c + -4 + uVar1 * 4) = 1;
    } while (uVar1 < DAT_0063578c);
  }
  return;
}

