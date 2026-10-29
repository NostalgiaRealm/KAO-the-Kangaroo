/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000cc50 FUN_1000cc50
 * Signature and identifiers may be inferred. Body: 1000cc50-1000ccb5
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_1000cc50(uint param_1)

{
  int iVar1;
  uint *puVar2;
  
  iVar1 = 0;
  puVar2 = &DAT_10016ba8;
  DAT_10016b64 = param_1;
  do {
    if (*puVar2 == param_1) {
      _DAT_10016b60 = *(undefined4 *)(iVar1 * 8 + 0x10016bac);
      return;
    }
    puVar2 = puVar2 + 2;
    iVar1 = iVar1 + 1;
  } while (puVar2 < &DAT_10016d10);
  if ((0x12 < param_1) && (param_1 < 0x25)) {
    _DAT_10016b60 = 0xd;
    return;
  }
  if ((0xbb < param_1) && (param_1 < 0xcb)) {
    _DAT_10016b60 = 8;
    return;
  }
  _DAT_10016b60 = 0x16;
  return;
}

