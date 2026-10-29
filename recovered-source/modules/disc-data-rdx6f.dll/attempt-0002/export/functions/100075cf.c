/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100075cf __amsg_exit
 * Signature and identifiers may be inferred. Body: 100075cf-100075fe
 * Decompiler message: 
 */

/* Library Function - Single Match
    __amsg_exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __amsg_exit(int param_1)

{
  if ((DAT_100deb60 == 1) || ((DAT_100deb60 == 0 && (DAT_100deb64 == 1)))) {
    FUN_1000ab00();
  }
  FUN_1000ab39(param_1);
  (*(code *)PTR___exit_1001e8b8)(0xff);
  return;
}

