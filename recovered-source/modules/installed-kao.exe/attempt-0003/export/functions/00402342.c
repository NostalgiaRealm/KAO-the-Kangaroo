/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402342 thunk_FUN_0040e270
 * Signature and identifiers may be inferred. Body: 00402342-00402346
 * Decompiler message: 
 */

void __fastcall thunk_FUN_0040e270(undefined4 *param_1)

{
  int iVar1;
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  pcStack_8 = reviewed_callback_004c50e8;
  pvStack_c = ExceptionList;
  uStack_4 = 0;
  ExceptionList = &pvStack_c;
  if (param_1[3] != 0) {
    ExceptionList = &pvStack_c;
    thunk_FUN_0049a740(param_1[3],0x58,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
    param_1[3] = 0;
  }
  iVar1 = param_1[2];
  *param_1 = 0;
  param_1[1] = 0;
  if (iVar1 != 0) {
    FUN_004b3526(iVar1,0xc,*(undefined4 *)(iVar1 + -4),thunk_FUN_0040e360);
    thunk_FUN_0049a740(iVar1 + -4,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
    param_1[2] = 0;
  }
  iVar1 = param_1[2];
  uStack_4 = 0xffffffff;
  if (iVar1 != 0) {
    FUN_004b3526(iVar1,0xc,*(undefined4 *)(iVar1 + -4),thunk_FUN_0040e360);
    thunk_FUN_0049a740(iVar1 + -4,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
  }
  ExceptionList = pvStack_c;
  return;
}

