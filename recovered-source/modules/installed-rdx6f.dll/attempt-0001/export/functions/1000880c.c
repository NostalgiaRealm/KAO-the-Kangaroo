/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000880c FUN_1000880c
 * Signature and identifiers may be inferred. Body: 1000880c-10008836
 * Decompiler message: 
 */

uint __cdecl FUN_1000880c(int param_1)

{
  uint uVar1;
  
  uVar1 = DAT_100e0684;
  while( true ) {
    if (DAT_100e0684 + DAT_100e0680 * 0x14 <= uVar1) {
      return 0;
    }
    if ((uint)(param_1 - *(int *)(uVar1 + 0xc)) < 0x100000) break;
    uVar1 = uVar1 + 0x14;
  }
  return uVar1;
}

