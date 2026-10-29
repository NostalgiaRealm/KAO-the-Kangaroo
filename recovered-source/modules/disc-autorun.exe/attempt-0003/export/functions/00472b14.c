/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00472b14 reviewed_launcher_00472b14
 * Signature and identifiers may be inferred. Body: 00472b14-00472c26
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_launcher_00472b14(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined *puStack_14;
  undefined1 *puStack_10;
  uint *puStack_8;
  
  puStack_10 = &stack0xfffffffc;
  puStack_8 = (uint *)0x0;
  puStack_14 = &UNK_00472c27;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (*(char *)(*(int *)PTR_DAT_0047cc8c + 0x8c) == '\0') {
    if (*(char *)(param_1 + 0x2d4) == '\0') {
      FUN_0044a460();
    }
    else {
      puStack_10 = &stack0xfffffffc;
      FUN_004441c0(_DAT_0047d8d4,0,param_3);
      FUN_00459094(0x472c3c,&puStack_8);
      FUN_00403d70((int *)&puStack_8,(undefined4 *)&UNK_00472c4c);
      FUN_0042c2ec(*(int *)(*(int *)PTR_DAT_0047cb9c + 0x2d0),puStack_8);
      FUN_004472d8(*(int **)PTR_DAT_0047cb9c,extraout_EDX,extraout_ECX);
      (**(code **)(**(int **)PTR_DAT_0047cb9c + 0x80))();
      FUN_0044a32c(*(int *)PTR_DAT_0047cc8c,(int)&PTR_reviewed_launcher_00432eb8_00475480,
                   (undefined4 *)PTR_DAT_0047cde4);
      FUN_0044a32c(*(int *)PTR_DAT_0047cc8c,(int)&PTR_reviewed_launcher_00432eb8_00472cd8,
                   (undefined4 *)PTR_DAT_0047c9cc);
      FUN_0044a32c(*(int *)PTR_DAT_0047cc8c,(int)&PTR_reviewed_launcher_00432eb8_00471f68,
                   (undefined4 *)PTR_DAT_0047ccf0);
      FUN_004472d0(*(int **)PTR_DAT_0047cb9c,extraout_EDX_00,extraout_ECX_00);
      (**(code **)(**(int **)PTR_DAT_0047c9cc + 0xd8))();
    }
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &UNK_00472c2e;
  puStack_14 = (undefined *)0x472c26;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

