/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10002b03 FUN_10002b03
 * Signature and identifiers may be inferred. Body: 10002b03-10002b56
 * Decompiler message: 
 */

undefined4 FUN_10002b03(void)

{
  DWORD *lpTlsValue;
  BOOL BVar1;
  DWORD DVar2;
  
  FUN_10002091();
  DAT_10007158 = TlsAlloc();
  if (DAT_10007158 != 0xffffffff) {
    lpTlsValue = (DWORD *)FUN_10003ea5(1,0x74);
    if (lpTlsValue != (DWORD *)0x0) {
      BVar1 = TlsSetValue(DAT_10007158,lpTlsValue);
      if (BVar1 != 0) {
        FUN_10002b75((int)lpTlsValue);
        DVar2 = GetCurrentThreadId();
        lpTlsValue[1] = 0xffffffff;
        *lpTlsValue = DVar2;
        return 1;
      }
    }
  }
  return 0;
}

