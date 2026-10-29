/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402450 thunk_FUN_004a6eb0
 * Signature and identifiers may be inferred. Body: 00402450-00402454
 * Decompiler message: 
 */

void thunk_FUN_004a6eb0(void)

{
  int iVar1;
  char acStack_10 [16];
  
  acStack_10._0_4_ = s_idididididididi_004dfbac._0_4_;
  acStack_10._4_4_ = s_idididididididi_004dfbac._4_4_;
  acStack_10._12_4_ = s_idididididididi_004dfbac._12_4_;
  acStack_10._8_4_ = s_idididididididi_004dfbac._8_4_;
  iVar1 = 0;
  do {
    acStack_10[iVar1] = acStack_10[iVar1] + -0x12;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0xf);
  thunk_FUN_0042ebd0(s_UniqueId____s__004dfb98,acStack_10);
  return;
}

