/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10004731 FUN_10004731
 * Signature and identifiers may be inferred. Body: 10004731-100047a9;100047af-100047de;100047e9-100047f7
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_10004731(void)

{
  bool bVar1;
  undefined *in_EAX;
  undefined3 extraout_var;
  
  if (DAT_100157b4 != 0) {
    if (DAT_100157a8 == 0) {
      DAT_1001589c = (uint)DAT_10015890 + _DAT_10015894;
      bVar1 = FUN_10002bac(0x10017ea0);
      DAT_100157a0 = CONCAT31(extraout_var,bVar1);
      if (DAT_100156e4 == 0) {
        return FUN_10004ab3;
      }
      in_EAX = (undefined *)FUN_100047f8();
      DAT_100157a8 = 1;
    }
    if (DAT_100156fc != 0) {
      return in_EAX;
    }
  }
  return (undefined *)((uint)in_EAX & 0xffff0000);
}

