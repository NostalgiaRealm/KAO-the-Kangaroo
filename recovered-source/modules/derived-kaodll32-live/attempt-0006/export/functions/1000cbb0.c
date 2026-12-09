/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000cbb0 FUN_1000cbb0
 * Signature and identifiers may be inferred. Body: 1000cbb0-1000cc2f
 * Decompiler message: 
 */

void __cdecl FUN_1000cbb0(UINT param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  
  DAT_10016ba4 = 1;
  DAT_10016ba0 = (undefined1)param_3;
  if (param_2 == 0) {
    if ((DAT_1001d028 != (undefined4 *)0x0) &&
       (puVar1 = (undefined4 *)(DAT_1001d024 + -4), DAT_1001d028 <= puVar1)) {
      do {
        if ((code *)*puVar1 != (code *)0x0) {
          (*(code *)*puVar1)();
        }
        puVar1 = puVar1 + -1;
      } while (DAT_1001d028 <= puVar1);
    }
    FUN_1000cc30((undefined4 *)&DAT_1001205c,(undefined4 *)&DAT_10012064);
  }
  FUN_1000cc30((undefined4 *)&DAT_10012068,(undefined4 *)&DAT_1001206c);
  if (param_3 == 0) {
                    /* WARNING: Subroutine does not return */
    ExitProcess(param_1);
  }
  return;
}

