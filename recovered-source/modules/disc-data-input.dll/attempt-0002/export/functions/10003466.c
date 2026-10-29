/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003466 __amsg_exit
 * Signature and identifiers may be inferred. Body: 10003466-10003495
 * Decompiler message: 
 */

/* Library Function - Single Match
    __amsg_exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __amsg_exit(int param_1)

{
  if ((DAT_1000a578 == 1) || ((DAT_1000a578 == 0 && (DAT_1000a57c == 1)))) {
    FUN_10005b0c();
  }
  FUN_10005b45(param_1);
  (*(code *)PTR___exit_100095c4)(0xff);
  return;
}

