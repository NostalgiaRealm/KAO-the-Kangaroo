/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100057e0 FUN_100057e0
 * Signature and identifiers may be inferred. Body: 100057e0-100058d8
 * Decompiler message: 
 */

HGLOBAL __cdecl FUN_100057e0(int param_1)

{
  HGLOBAL hMem;
  uint uVar1;
  ushort *puVar2;
  HGLOBAL local_38;
  int local_2c [5];
  uint local_18;
  
  if (param_1 == -1) {
    local_38 = (HGLOBAL)0x0;
  }
  else {
    hMem = FUN_100050d8(param_1);
    if (hMem == (HGLOBAL)0x0) {
      local_38 = (HGLOBAL)0x0;
    }
    else {
      FUN_10004f91(hMem,local_2c);
      uVar1 = FUN_100053b9(local_2c);
      local_38 = GlobalReAlloc(hMem,(uVar1 & 0xffff) + local_2c[0] + local_18,0);
      if (local_38 == (HGLOBAL)0x0) {
        GlobalFree(hMem);
        local_38 = (HGLOBAL)0x0;
      }
      if (local_38 != (HGLOBAL)0x0) {
        puVar2 = GlobalLock(local_38);
        uVar1 = FUN_100053b9((int *)puVar2);
        FUN_100058d9(param_1,(LPVOID)((uVar1 & 0xffff) + (uint)*puVar2 + (int)puVar2),local_18);
        GlobalUnlock(local_38);
      }
    }
  }
  return local_38;
}

