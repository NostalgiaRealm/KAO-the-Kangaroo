/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040277a thunk_FUN_004a8710
 * Signature and identifiers may be inferred. Body: 0040277a-0040277e
 * Decompiler message: 
 */

void thunk_FUN_004a8710(void)

{
  undefined4 *puVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (DAT_006357a0 != 0) {
    puVar1 = (undefined4 *)(DAT_0063579c + 0x34);
    do {
      puVar1[0x10] = 0;
      *puVar1 = 1;
      puVar1[0x11] = 0;
      puVar1[0xc] = 0;
      puVar1[0xe] = 0;
      puVar1[0xd] = 0xffffffff;
      puVar1[0xf] = 0xffffffff;
      puVar1 = puVar1 + 0x28;
      uVar2 = uVar2 + 1;
    } while (uVar2 < DAT_006357a0);
  }
  return;
}

