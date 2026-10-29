/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a40f FUN_1000a40f
 * Signature and identifiers may be inferred. Body: 1000a40f-1000a475
 * Decompiler message: 
 */

DWORD * FUN_1000a40f(void)

{
  DWORD dwErrCode;
  DWORD *lpTlsValue;
  BOOL BVar1;
  DWORD DVar2;
  
  dwErrCode = GetLastError();
  lpTlsValue = TlsGetValue(DAT_100209d8);
  if (lpTlsValue == (DWORD *)0x0) {
    lpTlsValue = (DWORD *)FUN_1000c63f(1,0x74);
    if (lpTlsValue != (DWORD *)0x0) {
      BVar1 = TlsSetValue(DAT_100209d8,lpTlsValue);
      if (BVar1 != 0) {
        FUN_1000a3fc((int)lpTlsValue);
        DVar2 = GetCurrentThreadId();
        lpTlsValue[1] = 0xffffffff;
        *lpTlsValue = DVar2;
        goto LAB_1000a46a;
      }
    }
    __amsg_exit(0x10);
  }
LAB_1000a46a:
  SetLastError(dwErrCode);
  return lpTlsValue;
}

