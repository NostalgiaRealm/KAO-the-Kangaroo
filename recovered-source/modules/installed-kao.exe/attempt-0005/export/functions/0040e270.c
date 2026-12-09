/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040e270 FUN_0040e270
 * Signature and identifiers may be inferred. Body: 0040e270-0040e326
 * Decompiler message: 
 */

void __fastcall FUN_0040e270(undefined4 *param_1)

{
  int iVar1;
  void *local_c;
  code *pcStack_8;
  undefined4 local_4;
  
  pcStack_8 = reviewed_callback_004c50e8;
  local_c = ExceptionList;
  local_4 = 0;
  ExceptionList = &local_c;
  if (param_1[3] != 0) {
    ExceptionList = &local_c;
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
  local_4 = 0xffffffff;
  if (iVar1 != 0) {
    FUN_004b3526(iVar1,0xc,*(undefined4 *)(iVar1 + -4),thunk_FUN_0040e360);
    thunk_FUN_0049a740(iVar1 + -4,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
  }
  ExceptionList = local_c;
  return;
}

