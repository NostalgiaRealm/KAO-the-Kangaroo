/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004024ff reviewed_ilt_target_00445310
 * Signature and identifiers may be inferred. Body: 004024ff-00402503
 * Decompiler message: 
 */

void reviewed_ilt_target_00445310(int *param_1,undefined4 param_2)

{
  short sVar1;
  ushort uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  
  piVar6 = param_1;
  for (iVar5 = 0x109; iVar5 != 0; iVar5 = iVar5 + -1) {
    *piVar6 = 0;
    piVar6 = piVar6 + 1;
  }
  uVar3 = thunk_FUN_0049ac00(param_2,1,0x3c,s_C__Tate_Tatuator_denis_asrc_flxp_004d2aa8);
  iVar5 = thunk_FUN_0049b0f0(uVar3,0x3d,s_C__Tate_Tatuator_denis_asrc_flxp_004d2aa8);
  param_1[1] = iVar5;
  iVar5 = thunk_FUN_0049a8d0(iVar5,uVar3,0x3e,s_C__Tate_Tatuator_denis_asrc_flxp_004d2aa8);
  *param_1 = iVar5;
  thunk_FUN_0049aa80(uVar3,0x3f,s_C__Tate_Tatuator_denis_asrc_flxp_004d2aa8);
  iVar5 = *param_1;
  if (*(short *)(iVar5 + 0xc) != 8) {
    thunk_FUN_0042ec60(s__s__must_be_8_bit_per_pixel__004d2a84,param_2);
  }
  sVar1 = *(short *)(iVar5 + 4);
  if (sVar1 != -0x50ee) {
    if (sVar1 == -0x50ef) {
      *(undefined4 *)(iVar5 + 0x50) = 0x80;
      *(uint *)(iVar5 + 0x10) = (uint)(*(int *)(iVar5 + 0x10) * 1000) / 0x46;
    }
    else {
      thunk_FUN_0042ec60(s__s__invalid_flx_file_magic__0x_0_004d2a58,param_2,sVar1);
    }
  }
  if (*(int *)(iVar5 + 0x10) == 0) {
    *(undefined4 *)(iVar5 + 0x10) = 1000;
  }
  param_1[0x108] = (int)(1000 / (ulonglong)*(uint *)(iVar5 + 0x10));
  param_1[0x104] = (uint)*(ushort *)(iVar5 + 8);
  uVar2 = *(ushort *)(iVar5 + 10);
  param_1[0x105] = (uint)uVar2;
  iVar4 = thunk_FUN_0049a540((uint)uVar2 * param_1[0x104],0x50,
                             s_C__Tate_Tatuator_denis_asrc_flxp_004d2aa8);
  param_1[0x102] = iVar4;
  param_1[0x106] = -1;
  param_1[0x107] = (uint)*(ushort *)(iVar5 + 6);
  param_1[0x103] = *param_1 + 0x80;
  return;
}

