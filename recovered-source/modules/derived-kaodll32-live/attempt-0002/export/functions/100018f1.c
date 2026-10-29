/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100018f1 FUN_100018f1
 * Signature and identifiers may be inferred. Body: 100018f1-10001989
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_100018f1(void)

{
  undefined4 uVar1;
  
  DAT_10017a0c = DAT_100120f0 * 2 + 100;
  DAT_10017a48 = FUN_10001b78(DAT_10017a0c);
  if (DAT_10017a48 == (undefined4 *)0x0) {
    uVar1 = 0;
  }
  else {
    if (DAT_100120f0 == 0) {
      *DAT_10017a48 = 0;
    }
    else {
      FUN_1000198a(DAT_100120ec + _DAT_10017a58,DAT_100120f0,(int)DAT_10017a48);
    }
    uVar1 = 1;
  }
  return uVar1;
}

