/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004912 FUN_10004912
 * Signature and identifiers may be inferred. Body: 10004912-1000492c
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10004912(undefined4 param_1)

{
  int iVar1;
  
  if (DAT_1000a5ec != (code *)0x0) {
    iVar1 = (*DAT_1000a5ec)(param_1);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}

