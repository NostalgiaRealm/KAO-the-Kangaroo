/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000a249 FUN_1000a249
 * Signature and identifiers may be inferred. Body: 1000a249-1000a2eb
 * Decompiler message: 
 */

void __cdecl FUN_1000a249(UINT param_1,int param_2,int param_3)

{
  HANDLE hProcess;
  undefined4 *puVar1;
  UINT uExitCode;
  
  FUN_1000a2ee();
  if (DAT_100dec18 == 1) {
    uExitCode = param_1;
    hProcess = GetCurrentProcess();
    TerminateProcess(hProcess,uExitCode);
  }
  DAT_100dec14 = 1;
  DAT_100dec10 = (undefined1)param_3;
  if (param_2 == 0) {
    if ((DAT_100e0678 != (undefined4 *)0x0) &&
       (puVar1 = (undefined4 *)(DAT_100e0674 - 4), DAT_100e0678 <= puVar1)) {
      do {
        if ((code *)*puVar1 != (code *)0x0) {
          (*(code *)*puVar1)();
        }
        puVar1 = puVar1 + -1;
      } while (DAT_100e0678 <= puVar1);
    }
    FUN_1000a300((undefined4 *)&DAT_1001c51c,(undefined4 *)&DAT_1001c724);
  }
  FUN_1000a300((undefined4 *)&DAT_1001c828,(undefined4 *)&DAT_1001c92c);
  if (param_3 == 0) {
    DAT_100dec18 = 1;
                    /* WARNING: Subroutine does not return */
    ExitProcess(param_1);
  }
  FUN_1000a2f7();
  return;
}

