/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10002c85 FUN_10002c85
 * Signature and identifiers may be inferred. Body: 10002c85-10002cbd
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10002c85(void)

{
  byte bVar1;
  
  bVar1 = (byte)DAT_10015790 & 7;
  DAT_10015798 = DAT_10015798 >> bVar1 | DAT_10015798 << 8 - bVar1;
  DAT_1001579c = DAT_1001579c + (uint)DAT_10015798;
  _DAT_100157a8 = 4;
  return;
}

