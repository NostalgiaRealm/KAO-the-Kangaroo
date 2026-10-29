/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bcd3a FUN_004bcd3a
 * Signature and identifiers may be inferred. Body: 004bcd3a-004bcd7c
 * Decompiler message: 
 */

int * FUN_004bcd3a(int param_1)

{
  int *piVar1;
  
  piVar1 = &DAT_004e31a0;
  if (DAT_004e31a0 != param_1) {
    do {
      piVar1 = piVar1 + 3;
      if (&DAT_004e31a0 + DAT_004e3220 * 3 <= piVar1) break;
    } while (*piVar1 != param_1);
  }
  if ((&DAT_004e31a0 + DAT_004e3220 * 3 <= piVar1) || (*piVar1 != param_1)) {
    piVar1 = (int *)0x0;
  }
  return piVar1;
}

