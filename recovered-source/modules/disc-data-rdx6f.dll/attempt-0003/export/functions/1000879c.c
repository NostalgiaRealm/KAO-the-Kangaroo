/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000879c FUN_1000879c
 * Signature and identifiers may be inferred. Body: 1000879c-100087c6
 * Decompiler message: 
 */

uint __cdecl FUN_1000879c(int param_1)

{
  uint uVar1;
  
  uVar1 = DAT_100e06a4;
  while( true ) {
    if (DAT_100e06a4 + DAT_100e06a0 * 0x14 <= uVar1) {
      return 0;
    }
    if ((uint)(param_1 - *(int *)(uVar1 + 0xc)) < 0x100000) break;
    uVar1 = uVar1 + 0x14;
  }
  return uVar1;
}

