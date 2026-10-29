/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00496320 reviewed_ilt_target_00496320
 * Signature and identifiers may be inferred. Body: 00496320-00496363
 * Decompiler message: 
 */

void reviewed_ilt_target_00496320(void)

{
  uint uVar1;
  undefined *puVar2;
  
  uVar1 = 0;
  if (DAT_005c8be8 != 0) {
    puVar2 = &DAT_005b45d8;
    do {
      thunk_FUN_00415940(puVar2);
      uVar1 = uVar1 + 1;
      puVar2 = puVar2 + 0xc0;
    } while (uVar1 < DAT_005c8be8);
    DAT_005c8be8 = 0;
    return;
  }
  DAT_005c8be8 = 0;
  return;
}

