/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10002bac FUN_10002bac
 * Signature and identifiers may be inferred. Body: 10002bac-10002c31
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool __cdecl FUN_10002bac(int param_1)

{
  DAT_10015794 = *(char *)(param_1 + 0x13) - 0x17U ^ *(char *)(param_1 + 0x14) + 0xbdU ^
                 *(char *)(param_1 + 0x12) + 0xbaU;
  _DAT_10015790 = 6;
  DAT_1001579c = 0;
  return *(char *)(param_1 + 0x11) != -0x60;
}

