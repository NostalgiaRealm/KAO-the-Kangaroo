/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10004371 FUN_10004371
 * Signature and identifiers may be inferred. Body: 10004371-10004486
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_10004371(void)

{
  undefined4 uVar1;
  
  _DAT_10015760 = 0;
  DAT_10017f14 = FUN_100030a4();
  if (DAT_10017f14 == -1) {
    _DAT_10015760 = 1;
    FUN_10003483((uint *)s__NoOP_10015f70);
    uVar1 = 1;
  }
  else {
    _llseek(DAT_10017f14,0,0);
    _lread(DAT_10017f14,&DAT_10017ea0,0x70);
    _lclose(DAT_10017f14);
    DAT_10017d3d = 0x90;
    if (DAT_10017eb1 == -0x70) {
      FUN_10003483((uint *)s__NoRD_10015f78);
      uVar1 = 1;
    }
    else {
      DAT_10017d3d = 0xa1;
      if (DAT_10017eb1 == -0x5f) {
        FUN_10003483((uint *)s__ERR2_10015f80);
        DAT_10015740 = 2;
      }
      *PTR_s_E__LASERLOK_LASERLOK_IN_100156bc = DAT_10017ec7;
      *PTR_DAT_100156cc = DAT_10017ec7;
      _DAT_100157c4 = DAT_10017ec8;
      uVar1 = 0;
    }
  }
  return uVar1;
}

