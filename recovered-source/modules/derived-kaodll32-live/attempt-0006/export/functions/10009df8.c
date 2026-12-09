/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10009df8 FUN_10009df8
 * Signature and identifiers may be inferred. Body: 10009df8-10009e50
 * Decompiler message: 
 */

void __cdecl FUN_10009df8(ushort param_1,int param_2)

{
  DAT_1001977c = param_1;
  for (DAT_10019780 = 0; DAT_10019780 < 8; DAT_10019780 = DAT_10019780 + 1) {
    *(short *)(param_2 + DAT_10019780 * 2) = (short)((int)(uint)DAT_1001977c >> 1);
  }
  return;
}

