/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040155a thunk_FUN_0043d1a0
 * Signature and identifiers may be inferred. Body: 0040155a-0040155e
 * Decompiler message: 
 */

void thunk_FUN_0043d1a0(void)

{
  undefined4 *puVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (DAT_0053eb78 != 0) {
    puVar1 = &DAT_0052b38c;
    do {
      if (*(char *)(puVar1 + -0x25) == '\0') {
        if (puVar1[-2] != -1) {
          *puVar1 = 0;
          puVar1[-1] = 0;
          puVar1[1] = 0xffffffff;
        }
        thunk_FUN_0045ac80(puVar1 + 0x26,0);
      }
      uVar2 = uVar2 + 1;
      puVar1 = puVar1 + 100;
    } while (uVar2 < DAT_0053eb78);
  }
  return;
}

