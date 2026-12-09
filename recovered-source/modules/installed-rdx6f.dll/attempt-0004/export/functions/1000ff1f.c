/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ff1f FUN_1000ff1f
 * Signature and identifiers may be inferred. Body: 1000ff1f-1000ffa5
 * Decompiler message: 
 */

void FUN_1000ff1f(void)

{
  size_t sVar1;
  
  sVar1 = _strlen(DAT_100dedcc);
  DAT_100dedc8 = (uint)(sVar1 == 3);
  sVar1 = _strlen(DAT_100dedd0);
  DAT_100dedc0 = (uint)(sVar1 == 3);
  DAT_100dedbc = 0;
  if (DAT_100dedc8 == 0) {
    DAT_100dedc4 = FUN_100105d0(DAT_100dedcc);
  }
  else {
    DAT_100dedc4 = 2;
  }
  EnumSystemLocalesA(FUN_1000ffa6,1);
  if ((((DAT_100dedd4 & 0x100) == 0) || ((DAT_100dedd4 & 0x200) == 0)) || ((DAT_100dedd4 & 7) == 0))
  {
    DAT_100dedd4 = 0;
  }
  return;
}

