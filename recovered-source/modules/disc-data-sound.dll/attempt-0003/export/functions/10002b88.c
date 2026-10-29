/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10002b88 FUN_10002b88
 * Signature and identifiers may be inferred. Body: 10002b88-10002bee
 * Decompiler message: 
 */

DWORD * FUN_10002b88(void)

{
  DWORD dwErrCode;
  DWORD *lpTlsValue;
  BOOL BVar1;
  DWORD DVar2;
  
  dwErrCode = GetLastError();
  lpTlsValue = TlsGetValue(DAT_10007158);
  if (lpTlsValue == (DWORD *)0x0) {
    lpTlsValue = (DWORD *)FUN_10003ea5(1,0x74);
    if (lpTlsValue != (DWORD *)0x0) {
      BVar1 = TlsSetValue(DAT_10007158,lpTlsValue);
      if (BVar1 != 0) {
        FUN_10002b75((int)lpTlsValue);
        DVar2 = GetCurrentThreadId();
        lpTlsValue[1] = 0xffffffff;
        *lpTlsValue = DVar2;
        goto LAB_10002be3;
      }
    }
    __amsg_exit(0x10);
  }
LAB_10002be3:
  SetLastError(dwErrCode);
  return lpTlsValue;
}

