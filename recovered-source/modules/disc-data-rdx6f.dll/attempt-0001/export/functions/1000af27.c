/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000af27 FUN_1000af27
 * Signature and identifiers may be inferred. Body: 1000af27-1000af95
 * Decompiler message: 
 */

uint __cdecl FUN_1000af27(uint param_1)

{
  void *extraout_ECX;
  bool bVar1;
  void *this;
  
  if (DAT_100ded68 == 0) {
    if ((0x40 < (int)param_1) && ((int)param_1 < 0x5b)) {
      return param_1 + 0x20;
    }
  }
  else {
    InterlockedIncrement(&DAT_100deef8);
    bVar1 = DAT_100deee8 != 0;
    this = extraout_ECX;
    if (bVar1) {
      InterlockedDecrement(&DAT_100deef8);
      this = (void *)0x13;
      FUN_10009f7d(0x13);
    }
    param_1 = FUN_1000af96(this,param_1);
    if (bVar1) {
      FUN_10009fde(0x13);
    }
    else {
      InterlockedDecrement(&DAT_100deef8);
    }
  }
  return param_1;
}

