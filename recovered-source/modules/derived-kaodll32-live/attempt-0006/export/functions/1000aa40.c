/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000aa40 __getdrive
 * Signature and identifiers may be inferred. Body: 1000aa40-1000aa7f
 * Decompiler message: 
 */

/* Library Function - Single Match
    __getdrive
   
   Library: Visual Studio 1998 Release */

int __cdecl __getdrive(void)

{
  DWORD DVar1;
  int iVar2;
  byte local_104;
  char local_103;
  
  iVar2 = 0;
  DVar1 = GetCurrentDirectoryA(0x104,(LPSTR)&local_104);
  if ((DVar1 != 0) && (local_103 == ':')) {
    iVar2 = _toupper((uint)local_104);
    iVar2 = iVar2 + -0x40;
  }
  return iVar2;
}

