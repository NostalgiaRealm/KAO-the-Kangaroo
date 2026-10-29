/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003701 initialization_table_entry_10003701
 * Signature and identifiers may be inferred. Body: 10003701-100037a8
 * Decompiler message: 
 */

void initialization_table_entry_10003701(void)

{
  int iVar1;
  undefined **ppuVar2;
  uint uVar3;
  undefined4 *puVar4;
  
  iVar1 = 0x14;
  if (DAT_1000bc60 == 0) {
    iVar1 = 0x200;
  }
  else if (0x13 < DAT_1000bc60) goto LAB_10003720;
  DAT_1000bc60 = iVar1;
LAB_10003720:
  DAT_1000ac54 = FUN_10005ffd(DAT_1000bc60,4);
  if (DAT_1000ac54 == (int *)0x0) {
    DAT_1000bc60 = 0x14;
    DAT_1000ac54 = FUN_10005ffd(0x14,4);
    if (DAT_1000ac54 == (int *)0x0) {
      __amsg_exit(0x1a);
    }
  }
  iVar1 = 0;
  ppuVar2 = &PTR_DAT_100095c8;
  do {
    *(undefined ***)(iVar1 + (int)DAT_1000ac54) = ppuVar2;
    ppuVar2 = ppuVar2 + 8;
    iVar1 = iVar1 + 4;
  } while ((int)ppuVar2 < 0x10009848);
  uVar3 = 0;
  puVar4 = &DAT_100095d8;
  do {
    iVar1 = *(int *)((&DAT_1000ab20)[(int)uVar3 >> 5] + (uVar3 & 0x1f) * 0x24);
    if ((iVar1 == -1) || (iVar1 == 0)) {
      *puVar4 = 0xffffffff;
    }
    puVar4 = puVar4 + 8;
    uVar3 = uVar3 + 1;
  } while ((int)puVar4 < 0x10009638);
  return;
}

