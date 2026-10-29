/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0049ec70 reviewed_ilt_target_0049ec70
 * Signature and identifiers may be inferred. Body: 0049ec70-0049ecb2
 * Decompiler message: 
 */

int reviewed_ilt_target_0049ec70(int param_1)

{
  int *piVar1;
  int iVar2;
  
  if (DAT_005e3564 != 0) {
    return 0;
  }
  iVar2 = 0;
  piVar1 = &DAT_005ccfb0;
  do {
    if (((piVar1[-4] != 0) && (*piVar1 == param_1)) && (0.1 < (float)piVar1[-3])) {
      iVar2 = iVar2 + 1;
    }
    piVar1 = piVar1 + 9;
  } while ((int)piVar1 < 0x5cd430);
  return iVar2;
}

