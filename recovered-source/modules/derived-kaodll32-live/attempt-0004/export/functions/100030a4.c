/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100030a4 FUN_100030a4
 * Signature and identifiers may be inferred. Body: 100030a4-100030f5
 * Decompiler message: 
 */

HFILE FUN_100030a4(void)

{
  HFILE HVar1;
  
  if (DAT_1001573c == 0) {
    HVar1 = _lopen(PTR_s_NOMOUSE_SP_100156d4,0x12);
  }
  else if (DAT_1001573c == 1) {
    HVar1 = _lopen(PTR_s_C__NOMOUSE_SP_100156c4,0x12);
  }
  else {
    HVar1 = 0;
  }
  return HVar1;
}

