/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 100106d0 FUN_100106d0
 * Signature and identifiers may be inferred. Body: 100106d0-1001073e
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_100106d0(uint param_1)

{
  HANDLE hFile;
  BOOL BVar1;
  DWORD DVar2;
  undefined4 uVar3;
  
  if ((param_1 < DAT_1001cf10) &&
     ((*(byte *)(*(int *)((int)&DAT_1001cf20 + ((int)(param_1 & 0xffffffe7) >> 3)) + 4 +
                (param_1 & 0x1f) * 8) & 1) != 0)) {
    hFile = (HANDLE)FUN_1000dba0(param_1);
    BVar1 = FlushFileBuffers(hFile);
    DVar2 = 0;
    if (BVar1 == 0) {
      DVar2 = GetLastError();
    }
    uVar3 = 0;
    if (DVar2 != 0) {
      _DAT_10016b60 = 9;
      DAT_10016b64 = DVar2;
      return 0xffffffff;
    }
  }
  else {
    _DAT_10016b60 = 9;
    uVar3 = 0xffffffff;
  }
  return uVar3;
}

