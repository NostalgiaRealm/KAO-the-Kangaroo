/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0045ad20 reviewed_ilt_target_0045ad20
 * Signature and identifiers may be inferred. Body: 0045ad20-0045ad7c
 * Decompiler message: 
 */

void reviewed_ilt_target_0045ad20(int *param_1)

{
  int iVar1;
  uint uVar2;
  
  if (param_1[7] != 0) {
    thunk_FUN_0049a740(param_1[7],0xb6,s_C__Tate_Tatuator_denis_asrc_mesh_004da3b4);
  }
  iVar1 = thunk_FUN_0049a380(*(int *)(*param_1 + 8) << 2,0xb7,
                             s_C__Tate_Tatuator_denis_asrc_mesh_004da3b4);
  param_1[7] = iVar1;
  uVar2 = 0;
  if (*(int *)(*param_1 + 8) != 0) {
    do {
      uVar2 = uVar2 + 1;
      *(undefined4 *)(param_1[7] + -4 + uVar2 * 4) = 0xffffffff;
    } while (uVar2 < *(uint *)(*param_1 + 8));
  }
  return;
}

