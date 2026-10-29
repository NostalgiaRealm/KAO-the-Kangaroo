/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10003639 FUN_10003639
 * Signature and identifiers may be inferred. Body: 10003639-100037d4
 * Decompiler message: 
 */

ushort __cdecl FUN_10003639(int param_1)

{
  ushort uVar1;
  uint local_404;
  uint local_400;
  uint local_3fc;
  ushort local_3f4 [500];
  uint local_c;
  ushort *local_8;
  
  uVar1 = 0;
  if (param_1 == -1) {
    uVar1 = 0;
  }
  else {
    local_400 = _llseek(param_1,0,2);
    _llseek(param_1,0,0);
    for (; 1000 < (int)local_400; local_400 = local_400 - 1000) {
      local_c = CONCAT22(local_c._2_2_,1000);
      _lread(param_1,local_3f4,1000);
      local_8 = local_3f4;
      local_404 = 0;
      local_3fc = (local_c & 0xffff) >> 1;
      while (local_3fc != 0) {
        uVar1 = uVar1 ^ local_8[local_404];
        local_404 = (uint)(ushort)((short)local_404 + 1);
        local_3fc = (uint)(ushort)((short)local_3fc - 1);
      }
    }
    local_c = CONCAT22(local_c._2_2_,(short)local_400);
    _lread(param_1,local_3f4,local_400 & 0xffff);
    local_8 = local_3f4;
    local_404 = 0;
    local_3fc = (local_c & 0xffff) >> 1;
    while (local_3fc != 0) {
      uVar1 = uVar1 ^ local_8[local_404];
      local_404 = (uint)(ushort)((short)local_404 + 1);
      local_3fc = (uint)(ushort)((short)local_3fc - 1);
    }
    _lclose(param_1);
    uVar1 = uVar1 & 0x7fff;
  }
  return uVar1;
}

