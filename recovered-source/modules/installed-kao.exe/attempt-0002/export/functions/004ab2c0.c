/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004ab2c0 reviewed_ilt_target_004ab2c0
 * Signature and identifiers may be inferred. Body: 004ab2c0-004ab32d
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_004ab2c0(undefined4 *param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  
  uVar3 = 0;
  if (DAT_00635738 != 0) {
    puVar4 = (uint *)(DAT_0063573c + 0x58);
    do {
      uVar1 = puVar4[-3];
      uVar2 = 0;
      if (*puVar4 != 0) {
        do {
          if ((*(byte *)(uVar1 + 0x18) & 0x3c) == 0x18) {
            *param_1 = *(undefined4 *)((uint)*(ushort *)(uVar1 + 0x10) * 0x10 + 4 + puVar4[-8]);
            return 1;
          }
          uVar1 = uVar1 + 0x20;
          uVar2 = uVar2 + 1;
        } while (uVar2 < *puVar4);
      }
      uVar3 = uVar3 + 1;
      puVar4 = puVar4 + 0x80;
    } while (uVar3 < DAT_00635738);
  }
  return 0;
}

