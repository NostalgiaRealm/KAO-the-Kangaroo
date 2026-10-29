/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100102bd FUN_100102bd
 * Signature and identifiers may be inferred. Body: 100102bd-100102f3
 * Decompiler message: 
 */

void FUN_100102bd(void)

{
  size_t sVar1;
  
  sVar1 = _strlen(DAT_100dedd0);
  DAT_100dedc0 = (uint)(sVar1 == 3);
  EnumSystemLocalesA(FUN_100102f4,1);
  if ((DAT_100dedd4 & 4) == 0) {
    DAT_100dedd4 = 0;
  }
  return;
}

