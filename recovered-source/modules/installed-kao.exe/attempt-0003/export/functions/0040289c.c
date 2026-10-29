/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040289c reviewed_ilt_target_0049e550
 * Signature and identifiers may be inferred. Body: 0040289c-004028a0
 * Decompiler message: 
 */

void reviewed_ilt_target_0049e550(void)

{
  int *piVar1;
  int iVar2;
  
  if (DAT_005e3564 == 0) {
    iVar2 = 0;
    piVar1 = &DAT_005ccfa0;
    do {
      if (*piVar1 != 0) {
        thunk_FUN_0049dcd0(iVar2);
      }
      piVar1 = piVar1 + 9;
      iVar2 = iVar2 + 1;
    } while ((int)piVar1 < 0x5cd420);
    iVar2 = 0;
    piVar1 = &DAT_005cd420;
    do {
      if (*piVar1 != 0) {
        reviewed_ilt_target_0049daa0(iVar2);
      }
      piVar1 = piVar1 + 0x16;
      iVar2 = iVar2 + 1;
    } while ((int)piVar1 < 0x5e3420);
  }
  return;
}

