/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000feaf FUN_1000feaf
 * Signature and identifiers may be inferred. Body: 1000feaf-1000ff35
 * Decompiler message: 
 */

void FUN_1000feaf(void)

{
  size_t sVar1;
  
  sVar1 = _strlen(DAT_100dedd4);
  DAT_100dedd0 = (uint)(sVar1 == 3);
  sVar1 = _strlen(DAT_100dedd8);
  DAT_100dedc8 = (uint)(sVar1 == 3);
  DAT_100dedc4 = 0;
  if (DAT_100dedd0 == 0) {
    DAT_100dedcc = FUN_10010560(DAT_100dedd4);
  }
  else {
    DAT_100dedcc = 2;
  }
  EnumSystemLocalesA(FUN_1000ff36,1);
  if ((((DAT_100deddc & 0x100) == 0) || ((DAT_100deddc & 0x200) == 0)) || ((DAT_100deddc & 7) == 0))
  {
    DAT_100deddc = 0;
  }
  return;
}

