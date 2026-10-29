/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a3de FUN_1000a3de
 * Signature and identifiers may be inferred. Body: 1000a3de-1000a3fb
 * Decompiler message: 
 */

void FUN_1000a3de(void)

{
  FUN_10009f81();
  if (DAT_100209d8 != 0xffffffff) {
    TlsFree(DAT_100209d8);
    DAT_100209d8 = 0xffffffff;
  }
  return;
}

