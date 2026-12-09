/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402b26 thunk_FUN_0040e3d0
 * Signature and identifiers may be inferred. Body: 00402b26-00402b2a
 * Decompiler message: 
 */

void __fastcall thunk_FUN_0040e3d0(int param_1)

{
  int iVar1;
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  pcStack_8 = reviewed_callback_004c5108;
  pvStack_c = ExceptionList;
  uStack_4 = 0;
  ExceptionList = &pvStack_c;
  thunk_FUN_00473bd0();
  iVar1 = *(int *)(param_1 + 8);
  uStack_4 = 0xffffffff;
  if (iVar1 != 0) {
    FUN_004b3526(iVar1,0x10,*(undefined4 *)(iVar1 + -4),thunk_FUN_0040e270);
    thunk_FUN_0049a740(iVar1 + -4,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
  }
  ExceptionList = pvStack_c;
  return;
}

