/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401028 reviewed_ilt_target_00432db0
 * Signature and identifiers may be inferred. Body: 00401028-0040102c
 * Decompiler message: 
 */

void reviewed_ilt_target_00432db0(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_00566028;
  for (iVar1 = 0x16; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = &DAT_00525c90;
  for (iVar1 = 0x16; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  DAT_0052586c = 100;
  DAT_00525c8c = 0;
  return;
}

