/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000e710 FUN_1000e710
 * Signature and identifiers may be inferred. Body: 1000e710-1000e739
 * Decompiler message: 
 */

byte __cdecl FUN_1000e710(uint param_1)

{
  if (DAT_1001cf10 <= param_1) {
    return 0;
  }
  return *(byte *)(*(int *)((int)&DAT_1001cf20 + ((int)(param_1 & 0xffffffe7) >> 3)) + 4 +
                  (param_1 & 0x1f) * 8) & 0x40;
}

