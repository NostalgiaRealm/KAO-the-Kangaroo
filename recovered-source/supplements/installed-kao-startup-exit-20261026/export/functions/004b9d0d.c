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

