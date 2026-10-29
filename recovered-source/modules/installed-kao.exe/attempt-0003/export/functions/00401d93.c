/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401d93 thunk_FUN_004516b0
 * Signature and identifiers may be inferred. Body: 00401d93-00401d97
 * Decompiler message: 
 */

void thunk_FUN_004516b0(undefined4 param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined1 auStack_40c [1024];
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c5209;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  FUN_004b364e(auStack_40c,s_text_localize_win_denis__s_004d4d48,param_1);
  puVar1 = (undefined4 *)thunk_FUN_0049a380(0x1c,0x57,s_c__tate_tatuator_denis_ainc_safe_004cd338);
  if (puVar1 == (undefined4 *)0x0) {
    DAT_0055a884 = (undefined4 *)0x0;
  }
  else {
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    uStack_4 = 2;
    puVar2 = puVar1;
    thunk_FUN_004737d0(auStack_40c,0,1,1,1);
    DAT_0055a884 = puVar1;
    puVar1 = puVar2;
  }
  uStack_4 = 0xffffffff;
  if (DAT_0055a884 == (undefined4 *)0x0) {
    thunk_FUN_0042ec60(s_Cannot_open_language_definition_f_004d4d14,auStack_40c,puVar1);
  }
  ExceptionList = pvStack_c;
  return;
}

