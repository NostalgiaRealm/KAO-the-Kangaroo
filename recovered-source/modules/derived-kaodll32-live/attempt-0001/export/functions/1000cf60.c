/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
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

