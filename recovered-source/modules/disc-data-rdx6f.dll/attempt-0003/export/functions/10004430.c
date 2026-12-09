/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10004430 FUN_10004430
 * Signature and identifiers may be inferred. Body: 10004430-1000448b
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_10004430(undefined4 param_1)

{
  uint uVar1;
  int *piVar2;
  
  DAT_100de0c0 = param_1;
  thunk_FUN_10003100();
  if (DAT_10025d20 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Rasterizer_initialized_again_wit_1001e3d4);
  }
  uVar1 = 0;
  _DAT_10025d14 = 0x3f800000;
  if (DAT_10025cb8 != 0) {
    piVar2 = &DAT_10028dc4;
    do {
      if (*piVar2 != 0) {
        return 1;
      }
      uVar1 = uVar1 + 1;
      piVar2 = piVar2 + 0xbf1;
    } while (uVar1 < DAT_10025cb8);
  }
  return 0;
}

