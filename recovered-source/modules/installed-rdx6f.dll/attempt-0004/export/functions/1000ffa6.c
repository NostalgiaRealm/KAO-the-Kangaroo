/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ffa6 FUN_1000ffa6
 * Signature and identifiers may be inferred. Body: 1000ffa6-100101a9
 * Decompiler message: 
 */

uint FUN_1000ffa6(char *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  void *pvVar4;
  void *this;
  void *this_00;
  void *this_01;
  byte local_7c [120];
  
  iVar1 = FUN_10010597(param_1);
  iVar2 = (*DAT_100deddc)(iVar1,(-(uint)(DAT_100dedc0 != 0) & 0xfffff005) + 0x1002,local_7c,0x78);
  if (iVar2 == 0) {
    DAT_100dedd4 = 0;
    return 1;
  }
  uVar3 = FUN_10011a50(this,DAT_100dedd0,local_7c);
  if (uVar3 == 0) {
    iVar2 = (*DAT_100deddc)(iVar1,(-(uint)(DAT_100dedc8 != 0) & 0xfffff002) + 0x1001,local_7c,0x78);
    if (iVar2 == 0) {
      DAT_100dedd4 = 0;
      return 1;
    }
    uVar3 = FUN_10011a50(this_00,DAT_100dedcc,local_7c);
    if (uVar3 == 0) {
      DAT_100dedd4 = DAT_100dedd4 | 0x304;
      DAT_100dedd8 = iVar1;
LAB_1001004c:
      DAT_100dedbc = iVar1;
    }
    else if ((DAT_100dedd4 & 2) == 0) {
      if ((DAT_100dedc4 == (void *)0x0) ||
         (iVar2 = FUN_10011b20(DAT_100dedcc,(char *)local_7c,DAT_100dedc4), iVar2 != 0)) {
        if (((DAT_100dedd4 & 1) == 0) && (iVar2 = FUN_100103fa((short)iVar1), iVar2 != 0)) {
          DAT_100dedd4 = DAT_100dedd4 | 1;
          DAT_100dedd8 = iVar1;
        }
      }
      else {
        DAT_100dedd4 = DAT_100dedd4 | 2;
        DAT_100dedd8 = iVar1;
        pvVar4 = (void *)_strlen((char *)DAT_100dedcc);
        if (pvVar4 == DAT_100dedc4) goto LAB_1001004c;
      }
    }
  }
  if ((DAT_100dedd4 & 0x300) == 0x300) goto LAB_10010196;
  iVar2 = (*DAT_100deddc)(iVar1,(-(uint)(DAT_100dedc8 != 0) & 0xfffff002) + 0x1001,local_7c,0x78);
  if (iVar2 == 0) {
    DAT_100dedd4 = 0;
    return 1;
  }
  uVar3 = FUN_10011a50(this_01,DAT_100dedcc,local_7c);
  if (uVar3 == 0) {
    DAT_100dedd4 = DAT_100dedd4 | 0x200;
    if (((DAT_100dedc8 == 0) && (DAT_100dedc4 != (void *)0x0)) &&
       (pvVar4 = (void *)_strlen((char *)DAT_100dedcc), pvVar4 == DAT_100dedc4)) {
      iVar2 = 1;
      goto LAB_10010175;
    }
  }
  else {
    if (((DAT_100dedc8 != 0) || (DAT_100dedc4 == (void *)0x0)) ||
       (iVar2 = FUN_10011b20(DAT_100dedcc,(char *)local_7c,DAT_100dedc4), iVar2 != 0))
    goto LAB_10010196;
    iVar2 = 0;
LAB_10010175:
    iVar2 = FUN_10010419(iVar1,iVar2);
    if (iVar2 == 0) goto LAB_10010196;
  }
  DAT_100dedd4 = DAT_100dedd4 | 0x100;
  if (DAT_100dedbc == 0) {
    DAT_100dedbc = iVar1;
  }
LAB_10010196:
  return ~DAT_100dedd4 >> 2 & 1;
}

