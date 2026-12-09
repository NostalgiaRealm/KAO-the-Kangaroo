/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10002a32 FUN_10002a32
 * Signature and identifiers may be inferred. Body: 10002a32-10002ad4
 * Decompiler message: 
 */

void __cdecl FUN_10002a32(UINT param_1,int param_2,int param_3)

{
  HANDLE hProcess;
  undefined4 *puVar1;
  UINT uExitCode;
  
  FUN_10002ad7();
  if (DAT_10007f30 == 1) {
    uExitCode = param_1;
    hProcess = GetCurrentProcess();
    TerminateProcess(hProcess,uExitCode);
  }
  DAT_10007f2c = 1;
  DAT_10007f28 = (undefined1)param_3;
  if (param_2 == 0) {
    if ((DAT_10009550 != (undefined4 *)0x0) &&
       (puVar1 = (undefined4 *)(DAT_1000954c - 4), DAT_10009550 <= puVar1)) {
      do {
        if ((code *)*puVar1 != (code *)0x0) {
          (*(code *)*puVar1)();
        }
        puVar1 = puVar1 + -1;
      } while (DAT_10009550 <= puVar1);
    }
    FUN_10002ae9((undefined4 *)&DAT_10007018,(undefined4 *)&DAT_10007020);
  }
  FUN_10002ae9((undefined4 *)&DAT_10007024,(undefined4 *)&DAT_10007028);
  if (param_3 == 0) {
    DAT_10007f30 = 1;
                    /* WARNING: Subroutine does not return */
    ExitProcess(param_1);
  }
  FUN_10002ae0();
  return;
}

