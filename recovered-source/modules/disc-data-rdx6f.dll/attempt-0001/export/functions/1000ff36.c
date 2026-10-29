/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000ff36 FUN_1000ff36
 * Signature and identifiers may be inferred. Body: 1000ff36-10010139
 * Decompiler message: 
 */

uint FUN_1000ff36(char *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  void *pvVar4;
  void *this;
  void *this_00;
  void *this_01;
  byte local_7c [120];
  
  iVar1 = FUN_10010527(param_1);
  iVar2 = (*DAT_100dede4)(iVar1,(-(uint)(DAT_100dedc8 != 0) & 0xfffff005) + 0x1002,local_7c,0x78);
  if (iVar2 == 0) {
    DAT_100deddc = 0;
    return 1;
  }
  uVar3 = FUN_100119e0(this,DAT_100dedd8,local_7c);
  if (uVar3 == 0) {
    iVar2 = (*DAT_100dede4)(iVar1,(-(uint)(DAT_100dedd0 != 0) & 0xfffff002) + 0x1001,local_7c,0x78);
    if (iVar2 == 0) {
      DAT_100deddc = 0;
      return 1;
    }
    uVar3 = FUN_100119e0(this_00,DAT_100dedd4,local_7c);
    if (uVar3 == 0) {
      DAT_100deddc = DAT_100deddc | 0x304;
      DAT_100dede0 = iVar1;
LAB_1000ffdc:
      DAT_100dedc4 = iVar1;
    }
    else if ((DAT_100deddc & 2) == 0) {
      if ((DAT_100dedcc == (void *)0x0) ||
         (iVar2 = FUN_10011ab0(DAT_100dedd4,(char *)local_7c,DAT_100dedcc), iVar2 != 0)) {
        if (((DAT_100deddc & 1) == 0) && (iVar2 = FUN_1001038a((short)iVar1), iVar2 != 0)) {
          DAT_100deddc = DAT_100deddc | 1;
          DAT_100dede0 = iVar1;
        }
      }
      else {
        DAT_100deddc = DAT_100deddc | 2;
        DAT_100dede0 = iVar1;
        pvVar4 = (void *)_strlen((char *)DAT_100dedd4);
        if (pvVar4 == DAT_100dedcc) goto LAB_1000ffdc;
      }
    }
  }
  if ((DAT_100deddc & 0x300) == 0x300) goto LAB_10010126;
  iVar2 = (*DAT_100dede4)(iVar1,(-(uint)(DAT_100dedd0 != 0) & 0xfffff002) + 0x1001,local_7c,0x78);
  if (iVar2 == 0) {
    DAT_100deddc = 0;
    return 1;
  }
  uVar3 = FUN_100119e0(this_01,DAT_100dedd4,local_7c);
  if (uVar3 == 0) {
    DAT_100deddc = DAT_100deddc | 0x200;
    if (((DAT_100dedd0 == 0) && (DAT_100dedcc != (void *)0x0)) &&
       (pvVar4 = (void *)_strlen((char *)DAT_100dedd4), pvVar4 == DAT_100dedcc)) {
      iVar2 = 1;
      goto LAB_10010105;
    }
  }
  else {
    if (((DAT_100dedd0 != 0) || (DAT_100dedcc == (void *)0x0)) ||
       (iVar2 = FUN_10011ab0(DAT_100dedd4,(char *)local_7c,DAT_100dedcc), iVar2 != 0))
    goto LAB_10010126;
    iVar2 = 0;
LAB_10010105:
    iVar2 = FUN_100103a9(iVar1,iVar2);
    if (iVar2 == 0) goto LAB_10010126;
  }
  DAT_100deddc = DAT_100deddc | 0x100;
  if (DAT_100dedc4 == 0) {
    DAT_100dedc4 = iVar1;
  }
LAB_10010126:
  return ~DAT_100deddc >> 2 & 1;
}

