/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401717 thunk_FUN_00473bd0
 * Signature and identifiers may be inferred. Body: 00401717-0040171b
 * Decompiler message: 
 */

void __fastcall thunk_FUN_00473bd0(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = param_1[2];
  *param_1 = 0;
  param_1[1] = 0;
  if (iVar1 != 0) {
    FUN_004b3526(iVar1,0x10,*(undefined4 *)(iVar1 + -4),thunk_FUN_0040e270);
    thunk_FUN_0049a740(iVar1 + -4,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
    param_1[2] = 0;
  }
  if (param_1[3] != 0) {
    thunk_FUN_0049a740(param_1[3],0x14b,s_C__Tate_Tatuator_denis_asrc_pars_004dc7a4);
    param_1[3] = 0;
  }
  param_1[6] = 0;
  return;
}

