/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010200 FUN_10010200
 * Signature and identifiers may be inferred. Body: 10010200-100102bc
 * Decompiler message: 
 */

uint FUN_10010200(char *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  void *this;
  byte local_7c [120];
  
  iVar1 = FUN_10010597(param_1);
  iVar2 = (*DAT_100deddc)(iVar1,(-(uint)(DAT_100dedc8 != 0) & 0xfffff002) + 0x1001,local_7c,0x78);
  if (iVar2 == 0) {
    DAT_100dedd4 = 0;
    return 1;
  }
  uVar3 = FUN_10011a50(this,DAT_100dedcc,local_7c);
  if (uVar3 == 0) {
    if (DAT_100dedc8 == 0) {
      iVar2 = 1;
      goto LAB_1001028c;
    }
  }
  else {
    if (((DAT_100dedc8 != 0) || (DAT_100dedc4 == (void *)0x0)) ||
       (iVar2 = FUN_10011b20(DAT_100dedcc,(char *)local_7c,DAT_100dedc4), iVar2 != 0))
    goto LAB_100102ab;
    iVar2 = 0;
LAB_1001028c:
    iVar2 = FUN_10010419(iVar1,iVar2);
    if (iVar2 == 0) goto LAB_100102ab;
  }
  DAT_100dedd4 = DAT_100dedd4 | 4;
  DAT_100dedbc = iVar1;
  DAT_100dedd8 = iVar1;
LAB_100102ab:
  return ~DAT_100dedd4 >> 2 & 1;
}

