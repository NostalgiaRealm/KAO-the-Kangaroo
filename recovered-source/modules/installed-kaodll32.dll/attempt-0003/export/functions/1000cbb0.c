/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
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

