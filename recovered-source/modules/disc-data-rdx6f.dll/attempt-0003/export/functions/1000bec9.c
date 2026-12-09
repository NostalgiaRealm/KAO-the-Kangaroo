/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000bec9 gap_routine_1000bec9
 * Signature and identifiers may be inferred. Body: 1000bec9-1000bf70
 * Decompiler message: 
 */

void gap_routine_1000bec9(void)

{
  int iVar1;
  undefined **ppuVar2;
  uint uVar3;
  undefined4 *puVar4;
  
  iVar1 = 0x14;
  if (DAT_100e0500 == 0) {
    iVar1 = 0x200;
  }
  else if (0x13 < DAT_100e0500) goto LAB_1000bee8;
  DAT_100e0500 = iVar1;
LAB_1000bee8:
  DAT_100df1a8 = FUN_1000c5cf(DAT_100e0500,4);
  if (DAT_100df1a8 == (int *)0x0) {
    DAT_100e0500 = 0x14;
    DAT_100df1a8 = FUN_1000c5cf(0x14,4);
    if (DAT_100df1a8 == (int *)0x0) {
      __amsg_exit(0x1a);
    }
  }
  iVar1 = 0;
  ppuVar2 = &PTR_DAT_10020ce0;
  do {
    *(undefined ***)(iVar1 + (int)DAT_100df1a8) = ppuVar2;
    ppuVar2 = ppuVar2 + 8;
    iVar1 = iVar1 + 4;
  } while ((int)ppuVar2 < 0x10020f60);
  uVar3 = 0;
  puVar4 = (undefined4 *)0x10020cf0;
  do {
    iVar1 = *(int *)((&DAT_100e0520)[(int)uVar3 >> 5] + (uVar3 & 0x1f) * 0x24);
    if ((iVar1 == -1) || (iVar1 == 0)) {
      *puVar4 = 0xffffffff;
    }
    puVar4 = puVar4 + 8;
    uVar3 = uVar3 + 1;
  } while ((int)puVar4 < 0x10020d50);
  return;
}

