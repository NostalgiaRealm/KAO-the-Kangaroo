/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000aa80 __chdrive
 * Signature and identifiers may be inferred. Body: 1000aa80-1000aaea
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __chdrive
   
   Library: Visual Studio 1998 Release */

int __cdecl __chdrive(int _Drive)

{
  BOOL BVar1;
  DWORD DVar2;
  char local_4 [4];
  
  if ((0 < _Drive) && (_Drive < 0x20)) {
    local_4[1] = 0x3a;
    local_4[2] = 0;
    local_4[0] = (char)_Drive + '@';
    BVar1 = SetCurrentDirectoryA(local_4);
    if (BVar1 != 0) {
      return 0;
    }
    DVar2 = GetLastError();
    FUN_1000cc50(DVar2);
    return -1;
  }
  _DAT_10016b60 = 0xd;
  DAT_10016b64 = 0xf;
  return -1;
}

