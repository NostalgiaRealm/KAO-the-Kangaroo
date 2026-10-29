/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100053b7 FUN_100053b7
 * Signature and identifiers may be inferred. Body: 100053b7-1000541d
 * Decompiler message: 
 */

DWORD * FUN_100053b7(void)

{
  DWORD dwErrCode;
  DWORD *lpTlsValue;
  BOOL BVar1;
  DWORD DVar2;
  
  dwErrCode = GetLastError();
  lpTlsValue = TlsGetValue(DAT_10009920);
  if (lpTlsValue == (DWORD *)0x0) {
    lpTlsValue = (DWORD *)FUN_10005ffd(1,0x74);
    if (lpTlsValue != (DWORD *)0x0) {
      BVar1 = TlsSetValue(DAT_10009920,lpTlsValue);
      if (BVar1 != 0) {
        FUN_100053a4((int)lpTlsValue);
        DVar2 = GetCurrentThreadId();
        lpTlsValue[1] = 0xffffffff;
        *lpTlsValue = DVar2;
        goto LAB_10005412;
      }
    }
    __amsg_exit(0x10);
  }
LAB_10005412:
  SetLastError(dwErrCode);
  return lpTlsValue;
}

