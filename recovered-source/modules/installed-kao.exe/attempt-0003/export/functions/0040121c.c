/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040121c reviewed_ilt_target_0044eba0
 * Signature and identifiers may be inferred. Body: 0040121c-00401220
 * Decompiler message: 
 */

int reviewed_ilt_target_0044eba0(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(*DAT_0055a7d8 + 0xc))(DAT_0055a7d8,&DAT_004c8d78,&DAT_0055a7e0,0);
  if (-1 < iVar1) {
    iVar1 = (**(code **)(*DAT_0055a7e0 + 0x2c))(DAT_0055a7e0,DWORD_ARRAY_004b1c80);
    if (-1 < iVar1) {
      iVar1 = (**(code **)(*DAT_0055a7e0 + 0x34))(DAT_0055a7e0,DAT_00634ce8,5);
      if (-1 < iVar1) {
        iVar1 = (**(code **)(*DAT_0055a7e0 + 0x1c))(DAT_0055a7e0);
        if (-1 < iVar1) {
          CallDLL(s_Mouse_init_done_succesfull_004d3698);
          iVar1 = 0;
        }
      }
    }
  }
  return iVar1;
}

