/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044ec30 reviewed_ilt_target_0044ec30
 * Signature and identifiers may be inferred. Body: 0044ec30-0044ec93
 * Decompiler message: 
 */

int reviewed_ilt_target_0044ec30(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(*DAT_0055a7d8 + 0xc))(DAT_0055a7d8,&DAT_004c8d88,&DAT_0055a7dc,0);
  if (-1 < iVar1) {
    iVar1 = (**(code **)(*DAT_0055a7dc + 0x2c))(DAT_0055a7dc,DWORD_ARRAY_004b2ca0);
    if (-1 < iVar1) {
      iVar1 = (**(code **)(*DAT_0055a7dc + 0x34))(DAT_0055a7dc,DAT_00634ce8,6);
      if (-1 < iVar1) {
        iVar1 = (**(code **)(*DAT_0055a7dc + 0x1c))(DAT_0055a7dc);
        if (-1 < iVar1) {
          CallDLL(s_Keyboard_init_done_succesfull_004d36fc);
          iVar1 = 0;
        }
      }
    }
  }
  return iVar1;
}

