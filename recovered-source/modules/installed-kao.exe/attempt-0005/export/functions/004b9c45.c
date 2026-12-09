/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b9c45 gap_routine_004b9c45
 * Signature and identifiers may be inferred. Body: 004b9c45-004b9c67
 * Decompiler message: 
 */

void gap_routine_004b9c45(void)

{
  int *piVar1;
  
  piVar1 = &DAT_006494a0;
  do {
    if (*piVar1 != 0) {
      FUN_004b5353(*piVar1);
      *piVar1 = 0;
    }
    piVar1 = piVar1 + 1;
  } while ((int)piVar1 < 0x6495a0);
  return;
}

