/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000a31a FUN_1000a31a
 * Signature and identifiers may be inferred. Body: 1000a31a-1000a36d
 * Decompiler message: 
 */

undefined4 FUN_1000a31a(void)

{
  DWORD *lpTlsValue;
  BOOL BVar1;
  DWORD DVar2;
  
  FUN_10009ee8();
  DAT_100209d8 = TlsAlloc();
  if (DAT_100209d8 != 0xffffffff) {
    lpTlsValue = (DWORD *)FUN_1000c5cf(1,0x74);
    if (lpTlsValue != (DWORD *)0x0) {
      BVar1 = TlsSetValue(DAT_100209d8,lpTlsValue);
      if (BVar1 != 0) {
        FUN_1000a38c((int)lpTlsValue);
        DVar2 = GetCurrentThreadId();
        lpTlsValue[1] = 0xffffffff;
        *lpTlsValue = DVar2;
        return 1;
      }
    }
  }
  return 0;
}

