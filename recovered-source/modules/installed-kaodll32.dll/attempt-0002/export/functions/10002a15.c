/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10002a15 FUN_10002a15
 * Signature and identifiers may be inferred. Body: 10002a15-10002bab
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_10002a15(void)

{
  undefined4 uVar1;
  int iVar2;
  uint local_10 [2];
  int local_8;
  
  _DAT_10015740 = 9;
  DAT_10017f14 = 0;
  DAT_10017f14 = _lopen(PTR_s_NOMOUSE_SP_100156d4,0x10);
  if (DAT_10017f14 == -1) {
    uVar1 = 1;
  }
  else {
    _llseek(DAT_10017f14,0,0);
    _lread(DAT_10017f14,&DAT_10017f20,0x70);
    _llseek(DAT_10017f14,0,0);
    _lread(DAT_10017f14,&DAT_10017d40,0x70);
    _lclose(DAT_10017f14);
    for (local_8 = 0; local_8 < 4; local_8 = local_8 + 1) {
      PTR_DAT_100157bc[local_8] = (&DAT_10017d87)[local_8];
    }
    FUN_1000a864(local_10);
    iVar2 = _strcmp(PTR_DAT_100157bc,(char *)local_10);
    if (iVar2 == 0) {
      _DAT_10015740 = 6;
      if ((&DAT_10017d87)[local_8] == 'F') {
        if ((&DAT_10017d88)[local_8] == '\x17') {
          if ((&DAT_10017d89)[local_8] == 'C') {
            _DAT_10015740 = 0;
            if (DAT_10017d7b == '\x01') {
              _DAT_10015754 = 1;
            }
            uVar1 = 0;
          }
          else {
            uVar1 = 1;
          }
        }
        else {
          uVar1 = 1;
        }
      }
      else {
        uVar1 = 1;
      }
    }
    else {
      _DAT_10015740 = 7;
      uVar1 = 1;
    }
  }
  return uVar1;
}

