/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401c58 thunk_FUN_00443620
 * Signature and identifiers may be inferred. Body: 00401c58-00401c5c
 * Decompiler message: 
 */

void thunk_FUN_00443620(void)

{
  undefined4 *puVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (DAT_0054c060 != 0) {
    puVar1 = &DAT_005435b4;
    do {
      thunk_FUN_00418140(puVar1,4);
      uVar2 = uVar2 + 1;
      puVar1 = puVar1 + 2;
    } while (uVar2 < DAT_0054c060);
  }
  thunk_FUN_00418140(&DAT_005431ac,4);
  thunk_FUN_00418140(&DAT_005495c8,4);
  thunk_FUN_00418140(&DAT_005431a8,4);
  thunk_FUN_00418140(&DAT_005455b0,4);
  thunk_FUN_00418140(&DAT_0054c064,4);
  thunk_FUN_00418140(&DAT_005495c4,4);
  uVar2 = 0;
  if (DAT_005495c4 != 0) {
    puVar1 = &DAT_0054a060;
    do {
      thunk_FUN_00418140(puVar1,0x10);
      uVar2 = uVar2 + 1;
      puVar1 = puVar1 + 4;
    } while (uVar2 < DAT_005495c4);
  }
  thunk_FUN_00418140(&DAT_004d0c7c,4);
  return;
}

