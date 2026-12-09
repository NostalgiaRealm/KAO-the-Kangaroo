/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401203 reviewed_ilt_target_00431780
 * Signature and identifiers may be inferred. Body: 00401203-00401207
 * Decompiler message: 
 */

void reviewed_ilt_target_00431780(void)

{
  undefined4 *puVar1;
  uint uVar2;
  
  DAT_00526214 = thunk_FUN_0049a540(DAT_006357a0 << 4,0x2f0,
                                    s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  uVar2 = 0;
  if (DAT_006357a0 != 0) {
    puVar1 = (undefined4 *)(DAT_00526214 + 4);
    do {
      puVar1[2] = 0;
      puVar1[-1] = 1;
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1 = puVar1 + 4;
      uVar2 = uVar2 + 1;
    } while (uVar2 < DAT_006357a0);
  }
  return;
}

