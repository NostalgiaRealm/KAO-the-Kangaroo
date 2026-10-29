/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10001670 __amsg_exit
 * Signature and identifiers may be inferred. Body: 10001670-1000169f
 * Decompiler message: 
 */

/* Library Function - Single Match
    __amsg_exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __amsg_exit(int param_1)

{
  if ((DAT_10007e80 == 1) || ((DAT_10007e80 == 0 && (DAT_10007e84 == 1)))) {
    FUN_100032dd();
  }
  FUN_10003316(param_1);
  (*(code *)PTR___exit_10007084)(0xff);
  return;
}

