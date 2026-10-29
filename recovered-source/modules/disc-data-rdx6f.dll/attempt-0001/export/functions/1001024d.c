/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1001024d FUN_1001024d
 * Signature and identifiers may be inferred. Body: 1001024d-10010283
 * Decompiler message: 
 */

void FUN_1001024d(void)

{
  size_t sVar1;
  
  sVar1 = _strlen(DAT_100dedd8);
  DAT_100dedc8 = (uint)(sVar1 == 3);
  EnumSystemLocalesA(FUN_10010284,1);
  if ((DAT_100deddc & 4) == 0) {
    DAT_100deddc = 0;
  }
  return;
}

