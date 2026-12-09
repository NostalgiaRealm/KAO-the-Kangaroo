/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004b27 FUN_10004b27
 * Signature and identifiers may be inferred. Body: 10004b27-10004b51
 * Decompiler message: 
 */

uint __cdecl FUN_10004b27(int param_1)

{
  uint uVar1;
  
  uVar1 = DAT_1000ac38;
  while( true ) {
    if (DAT_1000ac38 + DAT_1000ac34 * 0x14 <= uVar1) {
      return 0;
    }
    if ((uint)(param_1 - *(int *)(uVar1 + 0xc)) < 0x100000) break;
    uVar1 = uVar1 + 0x14;
  }
  return uVar1;
}

