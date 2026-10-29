/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10004b86 FUN_10004b86
 * Signature and identifiers may be inferred. Body: 10004b86-10004bc7;10004bd2-10004c51
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_10004b86(void)

{
  uint in_EAX;
  uint uVar1;
  
  DAT_10015720 = DAT_10015720 + 1;
  if (9 < DAT_10015720) {
    if (DAT_10015708 != 0) {
      return in_EAX;
    }
    uVar1 = DAT_10015784 + DAT_1001577c + _DAT_10015778;
    if (((uVar1 != 3) || (DAT_100157a8 != 5)) ||
       (uVar1 = DAT_100157ac + DAT_100157a4 + DAT_100157a0 + DAT_10015740, uVar1 != 0)) {
      return uVar1;
    }
    if (DAT_100158a0 != 1) {
      return 0;
    }
    in_EAX = 0;
  }
  return in_EAX & 0xffff0000;
}

