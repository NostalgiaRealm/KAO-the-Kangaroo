/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bcb92 FUN_004bcb92
 * Signature and identifiers may be inferred. Body: 004bcb92-004bcbf8
 * Decompiler message: 
 */

void FUN_004bcb92(uint param_1)

{
  uint *puVar1;
  int iVar2;
  
  iVar2 = 0;
  DAT_00647bc0 = param_1;
  puVar1 = &DAT_004e3038;
  do {
    if (param_1 == *puVar1) {
      DAT_00647bbc = *(undefined4 *)(iVar2 * 8 + 0x4e303c);
      return;
    }
    puVar1 = puVar1 + 2;
    iVar2 = iVar2 + 1;
  } while (puVar1 < &DAT_004e31a0);
  if ((0x12 < param_1) && (param_1 < 0x25)) {
    DAT_00647bbc = 0xd;
    return;
  }
  if ((param_1 < 0xbc) || (DAT_00647bbc = 8, 0xca < param_1)) {
    DAT_00647bbc = 0x16;
  }
  return;
}

