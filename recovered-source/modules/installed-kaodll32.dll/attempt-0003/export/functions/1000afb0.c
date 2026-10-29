/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000afb0 __amsg_exit
 * Signature and identifiers may be inferred. Body: 1000afb0-1000afe3
 * Decompiler message: 
 */

/* Library Function - Single Match
    __amsg_exit
   
   Library: Visual Studio 1998 Release */

void __cdecl __amsg_exit(int param_1)

{
  if ((DAT_100168b8 == 1) || ((DAT_100168b8 == 0 && (DAT_100168bc == 1)))) {
    __FF_MSGBANNER();
  }
  FUN_1000d7b0(param_1);
  (*(code *)PTR___exit_100168b4)(0xff);
  return;
}

