/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000cf60 FUN_1000cf60
 * Signature and identifiers may be inferred. Body: 1000cf60-1000cf81
 * Decompiler message: 
 */

void FUN_1000cf60(void)

{
  undefined4 *puVar1;
  
  puVar1 = &DAT_1001cf20;
  do {
    if ((LPVOID)*puVar1 != (LPVOID)0x0) {
      FUN_1000b9f0((LPVOID)*puVar1);
    }
    puVar1 = puVar1 + 1;
  } while (puVar1 < &DAT_1001d020);
  return;
}

