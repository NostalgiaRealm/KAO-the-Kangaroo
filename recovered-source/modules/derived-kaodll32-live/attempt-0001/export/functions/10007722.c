/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10007722 FUN_10007722
 * Signature and identifiers may be inferred. Body: 10007722-100077a6
 * Decompiler message: 
 */

int __cdecl FUN_10007722(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 + 0x96;
  return ((uVar1 % 0x1194) / 0x4b) * 0xb5 + (uVar1 / 0x1194) * 0x10000 + uVar1 % 0x1194;
}

