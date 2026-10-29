/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000ebc0 FUN_1000ebc0
 * Signature and identifiers may be inferred. Body: 1000ebc0-1000ec3f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int __cdecl FUN_1000ebc0(uint param_1,int param_2)

{
  byte *pbVar1;
  byte bVar2;
  byte bVar3;
  
  if (param_1 < DAT_1001cf10) {
    pbVar1 = (byte *)(*(int *)((int)&DAT_1001cf20 + ((int)(param_1 & 0xffffffe7) >> 3)) + 4 +
                     (param_1 & 0x1f) * 8);
    bVar2 = *pbVar1;
    if ((bVar2 & 1) != 0) {
      if (param_2 == 0x8000) {
        bVar3 = bVar2 & 0x7f;
      }
      else {
        if (param_2 != 0x4000) {
          _DAT_10016b60 = 0x16;
          return -1;
        }
        bVar3 = bVar2 | 0x80;
      }
      *pbVar1 = bVar3;
      return (-(uint)((bVar2 & 0x80) == 0) & 0x4000) + 0x4000;
    }
  }
  _DAT_10016b60 = 9;
  return -1;
}

