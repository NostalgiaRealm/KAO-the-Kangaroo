/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0049fc90 reviewed_ilt_target_0049fc90
 * Signature and identifiers may be inferred. Body: 0049fc90-0049fcb4
 * Decompiler message: 
 */

int reviewed_ilt_target_0049fc90(void)

{
  int iVar1;
  int *piVar2;
  
  if (DAT_005e3564 != 0) {
    return 0;
  }
  iVar1 = 0;
  piVar2 = &DAT_005ccfa0;
  do {
    if (*piVar2 != 0) {
      iVar1 = iVar1 + 1;
    }
    piVar2 = piVar2 + 9;
  } while ((int)piVar2 < 0x5cd420);
  return iVar1;
}

