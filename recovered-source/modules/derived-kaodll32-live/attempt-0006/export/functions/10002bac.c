/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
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

