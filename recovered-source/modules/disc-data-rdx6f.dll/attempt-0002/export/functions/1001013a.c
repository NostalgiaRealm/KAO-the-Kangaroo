/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1001013a FUN_1001013a
 * Signature and identifiers may be inferred. Body: 1001013a-1001018f
 * Decompiler message: 
 */

void FUN_1001013a(void)

{
  size_t sVar1;
  
  sVar1 = _strlen(DAT_100dedd4);
  DAT_100dedd0 = (uint)(sVar1 == 3);
  if (sVar1 == 3) {
    DAT_100dedcc = 2;
  }
  else {
    DAT_100dedcc = FUN_10010560(DAT_100dedd4);
  }
  EnumSystemLocalesA(FUN_10010190,1);
  if ((DAT_100deddc & 4) == 0) {
    DAT_100deddc = 0;
  }
  return;
}

