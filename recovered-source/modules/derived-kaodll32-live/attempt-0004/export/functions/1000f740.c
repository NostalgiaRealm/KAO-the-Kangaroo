/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000f740 FUN_1000f740
 * Signature and identifiers may be inferred. Body: 1000f740-1000f791
 * Decompiler message: 
 */

LPVOID __cdecl FUN_1000f740(int param_1,int param_2)

{
  LPVOID pvVar1;
  int iVar2;
  uint dwBytes;
  
  dwBytes = param_1 * param_2;
  if (dwBytes == 0) {
    dwBytes = 1;
  }
  do {
    if (dwBytes < 0xffffffe1) {
      pvVar1 = HeapAlloc(DAT_1001d020,8,dwBytes);
    }
    else {
      pvVar1 = (LPVOID)0x0;
    }
    if (pvVar1 != (LPVOID)0x0) {
      return pvVar1;
    }
    if (DAT_1001729c == 0) {
      return (LPVOID)0x0;
    }
    iVar2 = FUN_1000dfd0(dwBytes);
  } while (iVar2 != 0);
  return (LPVOID)0x0;
}

