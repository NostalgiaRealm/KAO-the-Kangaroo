/* Original installed-kao.exe SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Target-only supplemental entry 004b9c68; body 004b9c68-004b9d0c
 * Inspection pseudocode; identifiers/signatures may be inferred. Original bytes unchanged.
 */

void reviewed_crt_stream_table_initializer(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  uint uVar4;
  
  iVar1 = 0x14;
  if (DAT_00649480 == 0) {
    iVar1 = 0x200;
  }
  else if (0x13 < DAT_00649480) goto LAB_004b9c87;
  DAT_00649480 = iVar1;
LAB_004b9c87:
  DAT_0064812c = FUN_004bf129(DAT_00649480,4);
  if (DAT_0064812c == 0) {
    DAT_00649480 = 0x14;
    DAT_0064812c = FUN_004bf129(0x14,4);
    if (DAT_0064812c == 0) {
      __amsg_exit(0x1a);
    }
  }
  iVar2 = 0;
  iVar1 = 0x4e0c00;
  do {
    *(int *)(iVar2 + DAT_0064812c) = iVar1;
    iVar1 = iVar1 + 0x20;
    iVar2 = iVar2 + 4;
  } while (iVar1 < 0x4e0e80);
  uVar4 = 0;
  puVar3 = (undefined4 *)0x4e0c10;
  do {
    iVar1 = *(int *)((&DAT_006494a0)[(int)uVar4 >> 5] + (uVar4 & 0x1f) * 8);
    if ((iVar1 == -1) || (iVar1 == 0)) {
      *puVar3 = 0xffffffff;
    }
    puVar3 = puVar3 + 8;
    uVar4 = uVar4 + 1;
  } while ((int)puVar3 < 0x4e0c70);
  return;
}

