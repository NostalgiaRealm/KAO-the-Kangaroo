/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a38a FUN_1000a38a
 * Signature and identifiers may be inferred. Body: 1000a38a-1000a3dd
 * Decompiler message: 
 */

undefined4 FUN_1000a38a(void)

{
  DWORD *lpTlsValue;
  BOOL BVar1;
  DWORD DVar2;
  
  FUN_10009f58();
  DAT_100209d8 = TlsAlloc();
  if (DAT_100209d8 != 0xffffffff) {
    lpTlsValue = (DWORD *)FUN_1000c63f(1,0x74);
    if (lpTlsValue != (DWORD *)0x0) {
      BVar1 = TlsSetValue(DAT_100209d8,lpTlsValue);
      if (BVar1 != 0) {
        FUN_1000a3fc((int)lpTlsValue);
        DVar2 = GetCurrentThreadId();
        lpTlsValue[1] = 0xffffffff;
        *lpTlsValue = DVar2;
        return 1;
      }
    }
  }
  return 0;
}

