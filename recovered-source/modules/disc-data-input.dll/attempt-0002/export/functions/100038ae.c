/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100038ae FUN_100038ae
 * Signature and identifiers may be inferred. Body: 100038ae-10003950
 * Decompiler message: 
 */

void __cdecl FUN_100038ae(UINT param_1,int param_2,int param_3)

{
  HANDLE hProcess;
  undefined4 *puVar1;
  UINT uExitCode;
  
  FUN_10003953();
  if (DAT_1000a5c4 == 1) {
    uExitCode = param_1;
    hProcess = GetCurrentProcess();
    TerminateProcess(hProcess,uExitCode);
  }
  DAT_1000a5c0 = 1;
  DAT_1000a5bc = (undefined1)param_3;
  if (param_2 == 0) {
    if ((DAT_1000ac4c != (undefined4 *)0x0) &&
       (puVar1 = (undefined4 *)(DAT_1000ac48 - 4), DAT_1000ac4c <= puVar1)) {
      do {
        if ((code *)*puVar1 != (code *)0x0) {
          (*(code *)*puVar1)();
        }
        puVar1 = puVar1 + -1;
      } while (DAT_1000ac4c <= puVar1);
    }
    FUN_10003965((undefined4 *)&DAT_10009018,(undefined4 *)&DAT_10009020);
  }
  FUN_10003965((undefined4 *)&DAT_10009024,(undefined4 *)&DAT_10009028);
  if (param_3 == 0) {
    DAT_1000a5c4 = 1;
                    /* WARNING: Subroutine does not return */
    ExitProcess(param_1);
  }
  FUN_1000395c();
  return;
}

