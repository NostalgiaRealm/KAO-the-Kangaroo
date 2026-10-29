/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10004938 FUN_10004938
 * Signature and identifiers may be inferred. Body: 10004938-100049fb
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_10004938(void)

{
  bool bVar1;
  uint in_EAX;
  undefined3 extraout_var;
  uint uVar2;
  
  if (DAT_100157a8 == 4) {
    bVar1 = FUN_10002cbe(0x10017d40);
    in_EAX = CONCAT31(extraout_var,bVar1);
    DAT_100157a0 = DAT_100157a0 + in_EAX;
    _DAT_10015790 = _DAT_10015790 + -1;
    if (_DAT_10015790 == 0) {
      FUN_100049fc();
      DAT_100157ac = DAT_100157a0;
      DAT_100157a4 = DAT_100157a0;
      DAT_100157a8 = 5;
      uVar2 = DAT_1001577c + _DAT_10015778;
      if (((uVar2 != 2) || (uVar2 = DAT_100157a0 + DAT_10015740, uVar2 != 0)) || (DAT_1001589c != 1)
         ) {
        return uVar2;
      }
      in_EAX = 0;
    }
    else {
      DAT_100157a8 = 1;
    }
  }
  return in_EAX & 0xffff0000;
}

