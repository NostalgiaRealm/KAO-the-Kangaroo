/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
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

