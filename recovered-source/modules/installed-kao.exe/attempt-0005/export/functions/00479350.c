/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00479350 FUN_00479350
 * Signature and identifiers may be inferred. Body: 00479350-00479376
 * Decompiler message: 
 */

void FUN_00479350(void)

{
  undefined4 *puVar1;
  
  puVar1 = &DAT_0058d5a8;
  do {
    if (puVar1[6] == 1) {
      thunk_FUN_004790a0(puVar1,1);
    }
    puVar1 = puVar1 + 0x38;
  } while ((int)puVar1 < 0x5a95a8);
  return;
}

