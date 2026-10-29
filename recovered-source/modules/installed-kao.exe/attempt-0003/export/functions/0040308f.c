/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040308f reviewed_ilt_target_0049e450
 * Signature and identifiers may be inferred. Body: 0040308f-00403093
 * Decompiler message: 
 */

int reviewed_ilt_target_0049e450(void)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = 0;
  piVar2 = &DAT_005e7d38;
  do {
    if (*piVar2 != 0) {
      iVar1 = iVar1 + 1;
    }
    piVar2 = piVar2 + 0x15;
  } while ((int)piVar2 < 0x5edfa8);
  return iVar1;
}

