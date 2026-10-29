/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100102f4 FUN_100102f4
 * Signature and identifiers may be inferred. Body: 100102f4-10010379
 * Decompiler message: 
 */

uint FUN_100102f4(char *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  void *this;
  byte local_7c [120];
  
  iVar1 = FUN_10010597(param_1);
  iVar2 = (*DAT_100deddc)(iVar1,(-(uint)(DAT_100dedc0 != 0) & 0xfffff005) + 0x1002,local_7c,0x78);
  if (iVar2 == 0) {
    DAT_100dedd4 = 0;
    uVar3 = 1;
  }
  else {
    uVar3 = FUN_10011a50(this,DAT_100dedd0,local_7c);
    if (uVar3 == 0) {
      iVar2 = FUN_100103fa((short)iVar1);
      if (iVar2 != 0) {
        DAT_100dedd4 = DAT_100dedd4 | 4;
        DAT_100dedbc = iVar1;
        DAT_100dedd8 = iVar1;
      }
    }
    uVar3 = ~DAT_100dedd4 >> 2 & 1;
  }
  return uVar3;
}

