/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004010b4 thunk_FUN_004541e0
 * Signature and identifiers may be inferred. Body: 004010b4-004010b8
 * Decompiler message: 
 */

void thunk_FUN_004541e0(int *param_1,uint param_2,int param_3)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  uint uVar7;
  int iVar8;
  undefined4 uVar9;
  uint uStack_8;
  int iStack_4;
  
  uVar7 = param_2;
  thunk_FUN_0049a830(&iStack_4,4,param_2,0x3f,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  uVar9 = param_3;
  if (iStack_4 != DAT_004d580c) {
    thunk_FUN_0042ec60(s_LoadTracks____s___invalid_keys_m_004d57dc,param_3);
  }
  thunk_FUN_0049a830(&param_2,4,uVar7,0x42,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  if (param_2 == 0) {
    thunk_FUN_0042ec60(s_LoadTracks____s___no_tracks__004d57b8,uVar9);
  }
  iVar8 = thunk_FUN_0049a540(param_2 * 0x7c,0x45,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  uStack_8 = 0;
  *param_1 = iVar8;
  if (param_2 != 0) {
    param_3 = 0;
    do {
      iVar8 = param_3 + *param_1;
      thunk_FUN_0049a830(iVar8 + 0x3c,4,uVar7,0x4e,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830(iVar8 + 0x40,4,uVar7,0x4f,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830(iVar8 + 0x38,4,uVar7,0x50,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830(iVar8 + 0x44,4,uVar7,0x51,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      piVar1 = (int *)(iVar8 + 0x50);
      thunk_FUN_0049a830(piVar1,4,uVar7,0x5c,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      uVar9 = thunk_FUN_0049a8d0(*piVar1 * 0x3c,uVar7,0x5c,
                                 s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      piVar2 = (int *)(iVar8 + 0x58);
      *(undefined4 *)(iVar8 + 0x4c) = uVar9;
      thunk_FUN_0049a830(piVar2,4,uVar7,0x5d,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      uVar9 = thunk_FUN_0049a8d0(*piVar2 * 0x58,uVar7,0x5d,
                                 s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      *(undefined4 *)(iVar8 + 0x54) = uVar9;
      piVar3 = (int *)(iVar8 + 0x60);
      thunk_FUN_0049a830(piVar3,4,uVar7,0x5e,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      uVar9 = thunk_FUN_0049a8d0(*piVar3 << 4,uVar7,0x5e,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814
                                );
      *(undefined4 *)(iVar8 + 0x5c) = uVar9;
      piVar4 = (int *)(iVar8 + 0x68);
      thunk_FUN_0049a830(piVar4,4,uVar7,0x5f,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      uVar9 = thunk_FUN_0049a8d0(*piVar4 << 3,uVar7,0x5f,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814
                                );
      *(undefined4 *)(iVar8 + 100) = uVar9;
      piVar5 = (int *)(iVar8 + 0x70);
      thunk_FUN_0049a830(piVar5,4,uVar7,0x61,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      uVar9 = thunk_FUN_0049a8d0(*piVar5 << 4,uVar7,0x61,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814
                                );
      *(undefined4 *)(iVar8 + 0x6c) = uVar9;
      piVar6 = (int *)(iVar8 + 0x78);
      thunk_FUN_0049a830(piVar6,4,uVar7,0x62,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      uVar9 = thunk_FUN_0049a8d0(*piVar6 << 4,uVar7,0x62,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814
                                );
      *(undefined4 *)(iVar8 + 0x74) = uVar9;
      thunk_FUN_004509a0(*(undefined4 *)(iVar8 + 0x4c),*piVar1);
      thunk_FUN_004509c0(*(undefined4 *)(iVar8 + 0x54),*piVar2);
      thunk_FUN_004509e0(*(undefined4 *)(iVar8 + 100),*piVar4);
      thunk_FUN_00450a00(*(undefined4 *)(iVar8 + 0x6c),*piVar5);
      thunk_FUN_00450a00(*(undefined4 *)(iVar8 + 0x74),*piVar6);
      thunk_FUN_00450a20(*(undefined4 *)(iVar8 + 0x5c),*piVar3);
      thunk_FUN_004513b0(iVar8);
      uStack_8 = uStack_8 + 1;
      param_3 = param_3 + 0x7c;
    } while (uStack_8 < param_2);
  }
  return;
}

