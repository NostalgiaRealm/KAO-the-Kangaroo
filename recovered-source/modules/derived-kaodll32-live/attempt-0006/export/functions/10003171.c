/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10003171 FUN_10003171
 * Signature and identifiers may be inferred. Body: 10003171-100031d3
 * Decompiler message: 
 */

ushort __cdecl FUN_10003171(int param_1)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  for (uVar1 = 0; uVar1 < 0x400; uVar1 = uVar1 + 1) {
    uVar2 = *(ushort *)(param_1 + (uint)uVar1 * 2) ^ uVar2;
  }
  return uVar2;
}

