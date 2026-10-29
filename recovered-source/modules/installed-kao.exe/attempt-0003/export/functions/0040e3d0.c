/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040e3d0 FUN_0040e3d0
 * Signature and identifiers may be inferred. Body: 0040e3d0-0040e43c
 * Decompiler message: 
 */

void __fastcall FUN_0040e3d0(int param_1)

{
  int iVar1;
  void *local_c;
  code *pcStack_8;
  undefined4 local_4;
  
  pcStack_8 = reviewed_callback_004c5108;
  local_c = ExceptionList;
  local_4 = 0;
  ExceptionList = &local_c;
  thunk_FUN_00473bd0();
  iVar1 = *(int *)(param_1 + 8);
  local_4 = 0xffffffff;
  if (iVar1 != 0) {
    FUN_004b3526(iVar1,0x10,*(undefined4 *)(iVar1 + -4),thunk_FUN_0040e270);
    thunk_FUN_0049a740(iVar1 + -4,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
  }
  ExceptionList = local_c;
  return;
}

