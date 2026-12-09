/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040189d thunk_FUN_004a52f0
 * Signature and identifiers may be inferred. Body: 0040189d-004018a1
 * Decompiler message: 
 */

/* WARNING: Removing unreachable block (ram,0x004a53ec) */

void thunk_FUN_004a52f0(void)

{
  int iVar1;
  undefined1 auStack_10c [256];
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  pcStack_8 = reviewed_callback_004c5496;
  pvStack_c = ExceptionList;
  uStack_4 = 1;
  ExceptionList = &pvStack_c;
  thunk_FUN_004737d0(s_kao_set_004dfa34,1,0,0,1);
  iVar1 = 0;
  do {
    FUN_004b364e(auStack_10c,s_Key_s_004dfa2c,*(undefined4 *)((int)&PTR_DAT_004df95c + iVar1));
    thunk_FUN_00473590(auStack_10c,(&PTR_s_undef_004d3d20)[*(int *)((int)&DAT_00628be0 + iVar1)]);
    iVar1 = iVar1 + 4;
  } while (iVar1 < 0x38);
  thunk_FUN_00473460(s_Gamma_004dfa18,DAT_004d2d4c);
  thunk_FUN_00473460(s_MusicVolume_004dfa08,DAT_004d5da4);
  thunk_FUN_00473cf0(0);
  thunk_FUN_00473bd0();
  uStack_4 = 2;
  thunk_FUN_00473bd0();
  ExceptionList = pvStack_c;
  return;
}

