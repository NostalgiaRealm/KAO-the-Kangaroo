/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00493840 FUN_00493840
 * Signature and identifiers may be inferred. Body: 00493840-00493889
 * Decompiler message: 
 */

void FUN_00493840(void)

{
  uint uVar1;
  undefined4 *puVar2;
  
  uVar1 = 0;
  if (DAT_005b4510 != 0) {
    puVar2 = &DAT_005b4518;
    do {
      thunk_FUN_0049a740(*puVar2,0x26,s_C__Tate_Tatuator_denis_asrc_pict_004de708);
      uVar1 = uVar1 + 1;
      puVar2 = puVar2 + 2;
    } while (uVar1 < DAT_005b4510);
    DAT_005b4510 = 0;
    return;
  }
  DAT_005b4510 = 0;
  return;
}

