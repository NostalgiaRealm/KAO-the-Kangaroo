/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004015b4 reviewed_ilt_target_004370a0
 * Signature and identifiers may be inferred. Body: 004015b4-004015b8
 * Decompiler message: 
 */

void reviewed_ilt_target_004370a0(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (DAT_006357a0 != 0) {
    puVar2 = (undefined4 *)(DAT_0063579c + 0x6c);
    puVar1 = (undefined4 *)(DAT_00526214 + 8);
    do {
      puVar2[2] = puVar1[1];
      *puVar2 = *puVar1;
      puVar2[-2] = puVar1[-1];
      puVar2[-0xe] = puVar1[-2];
      puVar2 = puVar2 + 0x28;
      uVar3 = uVar3 + 1;
      puVar1 = puVar1 + 4;
    } while (uVar3 < DAT_006357a0);
  }
  thunk_FUN_004ab130(DAT_00557d3c & 3);
  return;
}

