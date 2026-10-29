/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004029f0 thunk_FUN_00499e10
 * Signature and identifiers may be inferred. Body: 004029f0-004029f4
 * Decompiler message: 
 */

uint thunk_FUN_00499e10(void)

{
  uint uVar1;
  undefined4 *puVar2;
  
  uVar1 = 0;
  puVar2 = &DAT_0063d4b0;
  if (DAT_006357ac != 0) {
    do {
      if (puVar2[0x27] == 0) break;
      puVar2 = puVar2 + 0x28;
      uVar1 = uVar1 + 1;
    } while (uVar1 < DAT_006357ac);
  }
  if (uVar1 == DAT_006357ac) {
    if (DAT_006357ac == 0x80) {
      return 0xffffffff;
    }
    puVar2 = &DAT_0063d4b0 + DAT_006357ac * 0x28;
    DAT_006357ac = DAT_006357ac + 1;
  }
  puVar2[0x27] = 1;
  puVar2[6] = 0x437f0000;
  puVar2[5] = 0x437f0000;
  puVar2[4] = 0x437f0000;
  puVar2[0xd] = 1;
  puVar2[0x16] = 0;
  puVar2[0x17] = 0;
  puVar2[0x18] = 0;
  return uVar1;
}

