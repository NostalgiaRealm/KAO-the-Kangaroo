/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10008a0c FUN_10008a0c
 * Signature and identifiers may be inferred. Body: 10008a0c-10008a74
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10008a0c(int param_1)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  for (uVar1 = 0; (uint)uVar1 < DAT_10017e14 >> 1; uVar1 = uVar1 + 1) {
    uVar2 = *(ushort *)(param_1 + (uint)uVar1 * 2) ^ uVar2;
  }
  return CONCAT22((ushort)(DAT_10017e14 >> 0x11),uVar2);
}

