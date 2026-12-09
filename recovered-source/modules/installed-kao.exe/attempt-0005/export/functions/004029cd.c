/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004029cd thunk_FUN_0043c400
 * Signature and identifiers may be inferred. Body: 004029cd-004029d1
 * Decompiler message: 
 */

void thunk_FUN_0043c400(void)

{
  char *pcVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (DAT_0053eb78 != 0) {
    pcVar1 = &DAT_0052b379;
    do {
      if (((-1 < pcVar1[-0x7f]) && (*pcVar1 != '\0')) && (*(int *)(pcVar1 + 0xff) != 0)) {
        thunk_FUN_004173b0(*(undefined4 *)(pcVar1 + -0x79),*pcVar1);
        thunk_FUN_004175a0(*(undefined4 *)(pcVar1 + -0x79),pcVar1 + -0x3d,pcVar1 + 0xd7,
                           *(undefined4 *)(pcVar1 + -0x11),pcVar1[-0x7e],
                           *(undefined4 *)(pcVar1 + -0x7d));
      }
      uVar2 = uVar2 + 1;
      pcVar1 = pcVar1 + 400;
    } while (uVar2 < DAT_0053eb78);
  }
  return;
}

