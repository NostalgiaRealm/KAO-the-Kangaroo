/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401d34 FUN_00401d34
 * Signature and identifiers may be inferred. Body: 00401d34-00401d38
 * Decompiler message: 
 */

void FUN_00401d34(void)

{
  uint uVar1;
  undefined4 *puVar2;
  
  uVar1 = 0;
  if (DAT_00627ef0 != 0) {
    puVar2 = &DAT_00623ef0;
    do {
      thunk_FUN_0049a740(*puVar2,0x13,s_C__Tate_Tatuator_denis_asrc_TexC_004df8a0);
      uVar1 = uVar1 + 1;
      puVar2 = puVar2 + 4;
    } while (uVar1 < DAT_00627ef0);
    DAT_00627ef0 = 0;
    return;
  }
  DAT_00627ef0 = 0;
  return;
}

