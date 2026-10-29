/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d0b thunk_FUN_004a8780
 * Signature and identifiers may be inferred. Body: 00402d0b-00402d0f
 * Decompiler message: 
 */

void thunk_FUN_004a8780(void)

{
  undefined1 *puVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (DAT_00635784 != 0) {
    puVar1 = (undefined1 *)(DAT_00635788 + 0x7c);
    do {
      *puVar1 = 1;
      puVar1 = puVar1 + 0x8c;
      uVar2 = uVar2 + 1;
    } while (uVar2 < DAT_00635784);
  }
  return;
}

