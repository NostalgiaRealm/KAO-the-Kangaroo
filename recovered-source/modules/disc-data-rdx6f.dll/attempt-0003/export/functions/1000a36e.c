/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000a36e FUN_1000a36e
 * Signature and identifiers may be inferred. Body: 1000a36e-1000a38b
 * Decompiler message: 
 */

void FUN_1000a36e(void)

{
  FUN_10009f11();
  if (DAT_100209d8 != 0xffffffff) {
    TlsFree(DAT_100209d8);
    DAT_100209d8 = 0xffffffff;
  }
  return;
}

