/* Original installed-kao.exe SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Target-only supplemental entry 004bf1da; body 004bf1da-004bf231
 * Inspection pseudocode; identifiers/signatures may be inferred. Original bytes unchanged.
 */

int reviewed_crt_close_all_streams(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = 3;
  if (3 < DAT_00649480) {
    do {
      iVar1 = *(int *)(DAT_0064812c + iVar2 * 4);
      if (iVar1 != 0) {
        if ((*(byte *)(iVar1 + 0xc) & 0x83) != 0) {
          iVar1 = FUN_004b40cc(iVar1);
          if (iVar1 != -1) {
            iVar3 = iVar3 + 1;
          }
        }
        if (0x13 < iVar2) {
          FUN_004b5353(*(undefined4 *)(DAT_0064812c + iVar2 * 4));
          *(undefined4 *)(DAT_0064812c + iVar2 * 4) = 0;
        }
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < DAT_00649480);
  }
  return iVar3;
}


/* Original installed-kao.exe SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Target-only supplemental entry 004b9070; body 004b9070-004b9078
 * Inspection pseudocode; identifiers/signatures may be inferred. Original bytes unchanged.
 */

void reviewed_crt_flush_all_wrapper(void)

{
  flsall(1);
  return;
}


/* Original installed-kao.exe SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Target-only supplemental entry 004a68e0; body 004a68e0-004a68e9
 * Inspection pseudocode; identifiers/signatures may be inferred. Original bytes unchanged.
 */

void reviewed_global_audio_shim_initializer(void)

{
  uRam00634d08 = 0;
  return;
}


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


/* Original installed-kao.exe SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Target-only supplemental entry 004b9d0d; body 004b9d0d-004b9d20
 * Inspection pseudocode; identifiers/signatures may be inferred. Original bytes unchanged.
 */

int reviewed_crt_stream_table_terminator(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = reviewed_crt_flush_all_wrapper();
  if (DAT_00647bfc != '\0') {
    iVar3 = 0;
    iVar1 = 3;
    if (3 < DAT_00649480) {
      do {
        iVar2 = *(int *)(DAT_0064812c + iVar1 * 4);
        if (iVar2 != 0) {
          if ((*(byte *)(iVar2 + 0xc) & 0x83) != 0) {
            iVar2 = FUN_004b40cc(iVar2);
            if (iVar2 != -1) {
              iVar3 = iVar3 + 1;
            }
          }
          if (0x13 < iVar1) {
            FUN_004b5353(*(undefined4 *)(DAT_0064812c + iVar1 * 4));
            *(undefined4 *)(DAT_0064812c + iVar1 * 4) = 0;
          }
        }
        iVar1 = iVar1 + 1;
      } while (iVar1 < DAT_00649480);
    }
    return iVar3;
  }
  return iVar1;
}


/* Original installed-kao.exe SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Target-only supplemental entry 004be1cb; body 004be1cb-004be1db
 * Inspection pseudocode; identifiers/signatures may be inferred. Original bytes unchanged.
 */

void reviewed_crt_install_exception_filter(void)

{
  DAT_00647e04 = CallDLL(FUN_004be185);
  return;
}


/* Original installed-kao.exe SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Target-only supplemental entry 004be1dc; body 004be1dc-004be1e8
 * Inspection pseudocode; identifiers/signatures may be inferred. Original bytes unchanged.
 */

void reviewed_crt_restore_exception_filter(void)

{
  CallDLL(DAT_00647e04);
  return;
}


