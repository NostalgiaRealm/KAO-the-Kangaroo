/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402842 thunk_FUN_0049e3b0
 * Signature and identifiers may be inferred. Body: 00402842-00402846
 * Decompiler message: 
 */

void thunk_FUN_0049e3b0(void)

{
  int *piVar1;
  
  piVar1 = &DAT_005cd464;
  do {
    if (piVar1[-0x11] != 0) {
      *piVar1 = *piVar1 + 1;
    }
    piVar1 = piVar1 + 0x16;
  } while (piVar1 < &DAT_005e3464);
  return;
}

