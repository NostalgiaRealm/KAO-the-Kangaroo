/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00430000 reviewed_ilt_target_00430000
 * Signature and identifiers may be inferred. Body: 00430000-00430064
 * Decompiler message: 
 */

void reviewed_ilt_target_00430000(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  
  DAT_00526218 = thunk_FUN_0049a380(DAT_005a95a8 * 4,0x1c9,
                                    s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  iVar2 = 0;
  if (0 < DAT_005a95a8) {
    puVar3 = &DAT_0057fe84;
    do {
      uVar1 = *puVar3;
      puVar3 = puVar3 + 0x23;
      *(undefined4 *)(DAT_00526218 + iVar2 * 4) = uVar1;
      iVar2 = iVar2 + 1;
    } while (iVar2 < DAT_005a95a8);
  }
  puVar3 = &DAT_00525064;
  for (iVar2 = 0x200; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0xffffffff;
    puVar3 = puVar3 + 1;
  }
  return;
}

