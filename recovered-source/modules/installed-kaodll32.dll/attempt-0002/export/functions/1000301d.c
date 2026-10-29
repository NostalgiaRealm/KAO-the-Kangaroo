/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000301d FUN_1000301d
 * Signature and identifiers may be inferred. Body: 1000301d-100030a3
 * Decompiler message: 
 */

undefined4 FUN_1000301d(void)

{
  undefined4 uVar1;
  
  DAT_10017f14 = 0;
  DAT_10017f14 = FUN_100030a4();
  if (DAT_10017f14 == -1) {
    uVar1 = 1;
  }
  else {
    _llseek(DAT_10017f14,0,0);
    _lwrite(DAT_10017f14,&DAT_10017f20,0x70);
    _lclose(DAT_10017f14);
    if (DAT_1001573c == 1) {
      FUN_1000b1a0(PTR_s_C__NOMOUSE_SP_100156c4);
    }
    uVar1 = 0;
  }
  return uVar1;
}

