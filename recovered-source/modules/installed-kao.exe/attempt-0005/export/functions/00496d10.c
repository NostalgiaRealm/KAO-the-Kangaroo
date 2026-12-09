/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00496d10 reviewed_ilt_target_00496d10
 * Signature and identifiers may be inferred. Body: 00496d10-00496d55
 * Decompiler message: 
 */

void reviewed_ilt_target_00496d10(void)

{
  uint uVar1;
  int *piVar2;
  
  uVar1 = 0;
  if (DAT_005c8bd8 != 0) {
    piVar2 = &DAT_005b4c24;
    do {
      if (*piVar2 == 0) {
        thunk_FUN_00496b10(uVar1);
      }
      uVar1 = uVar1 + 1;
      piVar2 = piVar2 + 0x14;
    } while (uVar1 < DAT_005c8bd8);
    DAT_005c8bd8 = 0;
    return;
  }
  DAT_005c8bd8 = 0;
  return;
}

