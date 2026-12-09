/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10010190 FUN_10010190
 * Signature and identifiers may be inferred. Body: 10010190-1001024c
 * Decompiler message: 
 */

uint FUN_10010190(char *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  void *this;
  byte local_7c [120];
  
  iVar1 = FUN_10010527(param_1);
  iVar2 = (*DAT_100dede4)(iVar1,(-(uint)(DAT_100dedd0 != 0) & 0xfffff002) + 0x1001,local_7c,0x78);
  if (iVar2 == 0) {
    DAT_100deddc = 0;
    return 1;
  }
  uVar3 = FUN_100119e0(this,DAT_100dedd4,local_7c);
  if (uVar3 == 0) {
    if (DAT_100dedd0 == 0) {
      iVar2 = 1;
      goto LAB_1001021c;
    }
  }
  else {
    if (((DAT_100dedd0 != 0) || (DAT_100dedcc == (void *)0x0)) ||
       (iVar2 = FUN_10011ab0(DAT_100dedd4,(char *)local_7c,DAT_100dedcc), iVar2 != 0))
    goto LAB_1001023b;
    iVar2 = 0;
LAB_1001021c:
    iVar2 = FUN_100103a9(iVar1,iVar2);
    if (iVar2 == 0) goto LAB_1001023b;
  }
  DAT_100deddc = DAT_100deddc | 4;
  DAT_100dedc4 = iVar1;
  DAT_100dede0 = iVar1;
LAB_1001023b:
  return ~DAT_100deddc >> 2 & 1;
}

