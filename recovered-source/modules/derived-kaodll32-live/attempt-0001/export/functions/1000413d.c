/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000413d FUN_1000413d
 * Signature and identifiers may be inferred. Body: 1000413d-1000424f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_1000413d(void)

{
  bool bVar1;
  undefined3 extraout_var;
  int iVar2;
  
  bVar1 = FUN_1000431f();
  DAT_1001573c = CONCAT31(extraout_var,bVar1);
  if ((DAT_1001573c == 1) &&
     (iVar2 = FUN_10004487(PTR_s_NOMOUSE_SP_100156d4,PTR_s_C__NOMOUSE_SP_100156c4), iVar2 == 0)) {
    DAT_10015740 = 5;
    return false;
  }
  _DAT_10015744 = _DAT_10015744 + 1;
  DAT_10017f14 = 0;
  DAT_10017f14 = FUN_100030a4();
  bVar1 = DAT_10017f14 != -1;
  if (bVar1) {
    _llseek(DAT_10017f14,0,0);
    _lread(DAT_10017f14,&DAT_10017f20,0x70);
    _llseek(DAT_10017f14,0,0);
    _lread(DAT_10017f14,&DAT_10017d40,0x70);
    FUN_10004250(0x10017d40);
    _llseek(DAT_10017f14,0,0);
    _lwrite(DAT_10017f14,&DAT_10017d40,0x70);
    _lclose(DAT_10017f14);
  }
  else {
    DAT_10015740 = 3;
  }
  return bVar1;
}

