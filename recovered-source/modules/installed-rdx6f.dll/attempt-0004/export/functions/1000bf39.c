/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bf39 gap_routine_1000bf39
 * Signature and identifiers may be inferred. Body: 1000bf39-1000bfe0
 * Decompiler message: 
 */

void gap_routine_1000bf39(void)

{
  int iVar1;
  undefined **ppuVar2;
  uint uVar3;
  undefined4 *puVar4;
  
  iVar1 = 0x14;
  if (DAT_100e04e0 == 0) {
    iVar1 = 0x200;
  }
  else if (0x13 < DAT_100e04e0) goto LAB_1000bf58;
  DAT_100e04e0 = iVar1;
LAB_1000bf58:
  DAT_100df188 = FUN_1000c63f(DAT_100e04e0,4);
  if (DAT_100df188 == (int *)0x0) {
    DAT_100e04e0 = 0x14;
    DAT_100df188 = FUN_1000c63f(0x14,4);
    if (DAT_100df188 == (int *)0x0) {
      __amsg_exit(0x1a);
    }
  }
  iVar1 = 0;
  ppuVar2 = &PTR_DAT_10020ce0;
  do {
    *(undefined ***)(iVar1 + (int)DAT_100df188) = ppuVar2;
    ppuVar2 = ppuVar2 + 8;
    iVar1 = iVar1 + 4;
  } while ((int)ppuVar2 < 0x10020f60);
  uVar3 = 0;
  puVar4 = (undefined4 *)0x10020cf0;
  do {
    iVar1 = *(int *)((&DAT_100e0500)[(int)uVar3 >> 5] + (uVar3 & 0x1f) * 0x24);
    if ((iVar1 == -1) || (iVar1 == 0)) {
      *puVar4 = 0xffffffff;
    }
    puVar4 = puVar4 + 8;
    uVar3 = uVar3 + 1;
  } while ((int)puVar4 < 0x10020d50);
  return;
}

