/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00442bb0 reviewed_ilt_target_00442bb0
 * Signature and identifiers may be inferred. Body: 00442bb0-00442c2d
 * Decompiler message: 
 */

void reviewed_ilt_target_00442bb0(int *param_1,int param_2)

{
  int iVar1;
  
  for (; param_2 != 0; param_2 = param_2 + -1) {
    iVar1 = *param_1;
    if (*(int *)(iVar1 + 4) != 0) {
      thunk_FUN_0049a740(*(int *)(iVar1 + 4),0x9b0,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
    }
    if (*(int *)(iVar1 + 0xc) != 0) {
      thunk_FUN_0049a740(*(int *)(iVar1 + 0xc),0x9b1,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
    }
    if (*(int *)(iVar1 + 0x14) != 0) {
      thunk_FUN_0049a740(*(int *)(iVar1 + 0x14),0x9b2,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
    }
    thunk_FUN_0049a740(iVar1,0x9b3,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
    param_1 = param_1 + 1;
  }
  return;
}

