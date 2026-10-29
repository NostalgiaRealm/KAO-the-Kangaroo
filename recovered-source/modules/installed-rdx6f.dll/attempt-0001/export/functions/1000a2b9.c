/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a2b9 FUN_1000a2b9
 * Signature and identifiers may be inferred. Body: 1000a2b9-1000a35b
 * Decompiler message: 
 */

void __cdecl FUN_1000a2b9(UINT param_1,int param_2,int param_3)

{
  HANDLE hProcess;
  undefined4 *puVar1;
  UINT uExitCode;
  
  FUN_1000a35e();
  if (DAT_100dec10 == 1) {
    uExitCode = param_1;
    hProcess = GetCurrentProcess();
    TerminateProcess(hProcess,uExitCode);
  }
  DAT_100dec0c = 1;
  DAT_100dec08 = (undefined1)param_3;
  if (param_2 == 0) {
    if ((DAT_100e0658 != (undefined4 *)0x0) &&
       (puVar1 = (undefined4 *)(DAT_100e0654 - 4), DAT_100e0658 <= puVar1)) {
      do {
        if ((code *)*puVar1 != (code *)0x0) {
          (*(code *)*puVar1)();
        }
        puVar1 = puVar1 + -1;
      } while (DAT_100e0658 <= puVar1);
    }
    FUN_1000a370((undefined4 *)&DAT_1001c51c,(undefined4 *)&DAT_1001c724);
  }
  FUN_1000a370((undefined4 *)&DAT_1001c828,(undefined4 *)&DAT_1001c92c);
  if (param_3 == 0) {
    DAT_100dec10 = 1;
                    /* WARNING: Subroutine does not return */
    ExitProcess(param_1);
  }
  FUN_1000a367();
  return;
}

