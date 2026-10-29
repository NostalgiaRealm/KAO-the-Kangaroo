/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0045aac0 reviewed_ilt_target_0045aac0
 * Signature and identifiers may be inferred. Body: 0045aac0-0045ab78
 * Decompiler message: 
 */

void reviewed_ilt_target_0045aac0(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  uVar1 = thunk_FUN_0049af10(param_2,0,0x86,s_C__Tate_Tatuator_denis_asrc_mesh_004da3b4);
  FUN_004b4122(uVar1,s_____sound_def_004da454);
  uVar4 = 0;
  if (*(int *)(param_1 + 8) != 0) {
    iVar5 = 0;
    do {
      iVar6 = *(int *)(param_1 + 0x10) + iVar5;
      uVar2 = thunk_FUN_00413e20(*(undefined4 *)(param_1 + 4),*(undefined4 *)(iVar6 + 0x14));
      uVar3 = thunk_FUN_00413dd0(*(undefined4 *)(param_1 + 4),*(undefined4 *)(iVar6 + 0x14));
      FUN_004b4122(uVar1,s__s__u__u__s_004da430,uVar2,*(undefined4 *)(iVar6 + 0x18),uVar3,iVar6);
      uVar4 = uVar4 + 1;
      iVar5 = iVar5 + 0x1c;
    } while (uVar4 < *(uint *)(param_1 + 8));
  }
  FUN_004b4122(uVar1,s______i_sounds_004da440,*(undefined4 *)(param_1 + 8));
  thunk_FUN_0049aa80(uVar1,0x8f,s_C__Tate_Tatuator_denis_asrc_mesh_004da3b4);
  return;
}

