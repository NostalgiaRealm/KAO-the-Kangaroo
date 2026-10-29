/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000d770 __FF_MSGBANNER
 * Signature and identifiers may be inferred. Body: 1000d770-1000d7ac
 * Decompiler message: 
 */

/* Library Function - Single Match
    __FF_MSGBANNER
   
   Library: Visual Studio 1998 Release */

void __cdecl __FF_MSGBANNER(void)

{
  if ((DAT_100168b8 == 1) || ((DAT_100168b8 == 0 && (DAT_100168bc == 1)))) {
    FUN_1000d7b0(0xfc);
    if (DAT_10017230 != (code *)0x0) {
      (*DAT_10017230)();
    }
    FUN_1000d7b0(0xff);
  }
  return;
}

