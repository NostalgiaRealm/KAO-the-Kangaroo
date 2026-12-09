/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000763f __amsg_exit
 * Signature and identifiers may be inferred. Body: 1000763f-1000766e
 * Decompiler message: 
 */

/* Library Function - Single Match
    __amsg_exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __amsg_exit(int param_1)

{
  if ((DAT_100deb58 == 1) || ((DAT_100deb58 == 0 && (DAT_100deb5c == 1)))) {
    FUN_1000ab70();
  }
  FUN_1000aba9(param_1);
  (*(code *)PTR___exit_1001e8b8)(0xff);
  return;
}

