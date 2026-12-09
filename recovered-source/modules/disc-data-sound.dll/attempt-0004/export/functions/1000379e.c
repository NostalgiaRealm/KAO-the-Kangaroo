/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 1000379e initialization_table_entry_1000379e
 * Signature and identifiers may be inferred. Body: 1000379e-10003845
 * Decompiler message: 
 */

void initialization_table_entry_1000379e(void)

{
  int iVar1;
  undefined **ppuVar2;
  uint uVar3;
  undefined4 *puVar4;
  
  iVar1 = 0x14;
  if (DAT_10009420 == 0) {
    iVar1 = 0x200;
  }
  else if (0x13 < DAT_10009420) goto LAB_100037bd;
  DAT_10009420 = iVar1;
LAB_100037bd:
  DAT_10008408 = FUN_10003ea5(DAT_10009420,4);
  if (DAT_10008408 == (int *)0x0) {
    DAT_10009420 = 0x14;
    DAT_10008408 = FUN_10003ea5(0x14,4);
    if (DAT_10008408 == (int *)0x0) {
      __amsg_exit(0x1a);
    }
  }
  iVar1 = 0;
  ppuVar2 = &PTR_DAT_10007218;
  do {
    *(undefined ***)(iVar1 + (int)DAT_10008408) = ppuVar2;
    ppuVar2 = ppuVar2 + 8;
    iVar1 = iVar1 + 4;
  } while ((int)ppuVar2 < 0x10007498);
  uVar3 = 0;
  puVar4 = &DAT_10007228;
  do {
    iVar1 = *(int *)((&DAT_10009440)[(int)uVar3 >> 5] + (uVar3 & 0x1f) * 0x24);
    if ((iVar1 == -1) || (iVar1 == 0)) {
      *puVar4 = 0xffffffff;
    }
    puVar4 = puVar4 + 8;
    uVar3 = uVar3 + 1;
  } while ((int)puVar4 < 0x10007288);
  return;
}

