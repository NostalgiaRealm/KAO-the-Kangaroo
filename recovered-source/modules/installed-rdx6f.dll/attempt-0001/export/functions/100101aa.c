/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100101aa FUN_100101aa
 * Signature and identifiers may be inferred. Body: 100101aa-100101ff
 * Decompiler message: 
 */

void FUN_100101aa(void)

{
  size_t sVar1;
  
  sVar1 = _strlen(DAT_100dedcc);
  DAT_100dedc8 = (uint)(sVar1 == 3);
  if (sVar1 == 3) {
    DAT_100dedc4 = 2;
  }
  else {
    DAT_100dedc4 = FUN_100105d0(DAT_100dedcc);
  }
  EnumSystemLocalesA(FUN_10010200,1);
  if ((DAT_100dedd4 & 4) == 0) {
    DAT_100dedd4 = 0;
  }
  return;
}

