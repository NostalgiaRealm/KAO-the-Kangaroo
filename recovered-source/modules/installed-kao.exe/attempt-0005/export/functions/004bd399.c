/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bd399 gap_routine_004bd399
 * Signature and identifiers may be inferred. Body: 004bd399-004bd3c9
 * Decompiler message: 
 */

undefined4 gap_routine_004bd399(int param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  piVar1 = &DAT_004e3228;
  do {
    if (param_1 == *piVar1) break;
    piVar1 = piVar1 + 2;
    iVar2 = iVar2 + 1;
  } while (piVar1 < &DAT_004e32b8);
  if (param_1 == (&DAT_004e3228)[iVar2 * 2]) {
    return *(undefined4 *)(iVar2 * 8 + 0x4e322c);
  }
  return 0;
}

