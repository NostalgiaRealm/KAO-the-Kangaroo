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

