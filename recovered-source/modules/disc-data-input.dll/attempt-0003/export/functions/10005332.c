/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005332 FUN_10005332
 * Signature and identifiers may be inferred. Body: 10005332-10005385
 * Decompiler message: 
 */

undefined4 FUN_10005332(void)

{
  DWORD *lpTlsValue;
  BOOL BVar1;
  DWORD DVar2;
  
  FUN_100049de();
  DAT_10009920 = TlsAlloc();
  if (DAT_10009920 != 0xffffffff) {
    lpTlsValue = (DWORD *)FUN_10005ffd(1,0x74);
    if (lpTlsValue != (DWORD *)0x0) {
      BVar1 = TlsSetValue(DAT_10009920,lpTlsValue);
      if (BVar1 != 0) {
        FUN_100053a4((int)lpTlsValue);
        DVar2 = GetCurrentThreadId();
        lpTlsValue[1] = 0xffffffff;
        *lpTlsValue = DVar2;
        return 1;
      }
    }
  }
  return 0;
}

