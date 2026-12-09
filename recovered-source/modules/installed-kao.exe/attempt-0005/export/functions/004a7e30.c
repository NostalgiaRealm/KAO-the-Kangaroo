/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a7e30 reviewed_ilt_target_004a7e30
 * Signature and identifiers may be inferred. Body: 004a7e30-004a7e66
 * Decompiler message: 
 */

undefined * reviewed_ilt_target_004a7e30(uint param_1,int param_2)

{
  char *pcVar1;
  
  DAT_006356e8 = 0x20;
  DAT_006356f3 = 0;
  if (param_2 != 0) {
    pcVar1 = (char *)0x6356f2;
    do {
      *pcVar1 = ((byte)param_1 & 1) + 0x30;
      param_1 = param_1 >> 1;
      pcVar1 = pcVar1 + -1;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return &DAT_006356e8;
}

