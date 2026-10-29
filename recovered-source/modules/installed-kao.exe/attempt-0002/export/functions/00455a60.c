/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00455a60 FUN_00455a60
 * Signature and identifiers may be inferred. Body: 00455a60-00455e2c
 * Decompiler message: 
 */

void FUN_00455a60(int param_1,uint param_2,int param_3,int param_4,undefined4 param_5,uint param_6)

{
  uint *puVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint local_8;
  
  uVar4 = param_6;
  local_8 = 0;
  if (param_2 != 0) {
    iVar8 = param_1 + 0x80;
    do {
      puVar1 = (uint *)(iVar8 + -0x4c);
      *(int *)(iVar8 + -100) = param_3;
      thunk_FUN_0049a830(puVar1,4,uVar4,0x14e,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      if (param_3 == 1) {
        *puVar1 = *puVar1 | 0x100000;
      }
      thunk_FUN_0049a830(iVar8,4,uVar4,0x152,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      puVar1 = (uint *)(iVar8 + -0x3c);
      thunk_FUN_0049a830(puVar1,4,uVar4,0x153,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830((int *)(iVar8 + -0x30),4,uVar4,0x154,
                         s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830(iVar8 + -0x2c,4,uVar4,0x155,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830(iVar8 + 0x18,0x20,uVar4,0x156,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830(iVar8 + 0x124,4,uVar4,0x157,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830(iVar8 + 300,4,uVar4,0x158,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830(iVar8 + 0x130,4,uVar4,0x159,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      *(int *)(iVar8 + -0x28) = *(int *)(iVar8 + -0x2c) + *(int *)(iVar8 + -0x30);
      thunk_FUN_0049a830(iVar8 + -0x7c,0x18,uVar4,0x15d,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814)
      ;
      if (*(int *)(iVar8 + -0x28) == 0) {
        thunk_FUN_0042ec60(s__s__type__i_object__i__empty__004d5bd4,param_5,param_3,local_8);
      }
      uVar5 = thunk_FUN_0049a8d0(*puVar1 << 4,uVar4,0x161,
                                 s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      *(undefined4 *)(iVar8 + -0x48) = uVar5;
      uVar5 = thunk_FUN_0049a8d0(*(int *)(iVar8 + -0x28) << 5,uVar4,0x162,
                                 s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      *(undefined4 *)(iVar8 + -0x34) = uVar5;
      uVar5 = thunk_FUN_0049a380(*puVar1 << 2,0x165,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      *(undefined4 *)(iVar8 + 0x98) = uVar5;
      uVar5 = thunk_FUN_0049a380(*puVar1 << 2,0x166,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      *(undefined4 *)(iVar8 + 0x9c) = uVar5;
      uVar6 = 0;
      if (*puVar1 != 0) {
        iVar7 = 0;
        do {
          uVar6 = uVar6 + 1;
          iVar3 = iVar7 + 0xc;
          iVar7 = iVar7 + 0x10;
          *(undefined4 *)(*(int *)(iVar8 + 0x9c) + -4 + uVar6 * 4) =
               *(undefined4 *)(iVar3 + *(int *)(iVar8 + -0x48));
          *(undefined4 *)(*(int *)(iVar8 + 0x98) + -4 + uVar6 * 4) =
               *(undefined4 *)(*(int *)(iVar8 + 0x9c) + -4 + uVar6 * 4);
        } while (uVar6 < *puVar1);
      }
      param_6 = 0;
      if (*(int *)(iVar8 + -0x28) != 0) {
        param_1 = 0;
        do {
          iVar7 = *(int *)(iVar8 + -0x34) + param_1;
          *(ushort *)(iVar7 + 0x18) = *(ushort *)(iVar7 + 0x18) & 0xbfff;
          *(undefined2 *)(iVar7 + 0x1a) = 0xffff;
          if ((((*puVar1 <= (uint)*(ushort *)(iVar7 + 0x10)) ||
               (uVar6 = *puVar1, uVar6 <= *(ushort *)(iVar7 + 0x12))) ||
              (uVar6 <= *(ushort *)(iVar7 + 0x14))) || (uVar6 <= *(ushort *)(iVar7 + 0x16))) {
            thunk_FUN_0042ec60(s__s__type___i_object__i__vertex_o_004d5b9c,param_5,param_3,local_8);
          }
          param_6 = param_6 + 1;
          param_1 = param_1 + 0x20;
        } while (param_6 < *(uint *)(iVar8 + -0x28));
      }
      if (param_3 == 1) {
        uVar5 = thunk_FUN_004541e0(iVar8 + 0x7c,uVar4,param_5);
        *(undefined4 *)(iVar8 + 0x78) = uVar5;
      }
      else {
        *(undefined4 *)(iVar8 + 0x84) = 0;
        *(undefined4 *)(iVar8 + 0x78) = 0;
      }
      if (param_4 != 0) {
        *(undefined4 *)(iVar8 + 0x94) = *(undefined4 *)(iVar8 + -0x48);
        uVar5 = thunk_FUN_0049a380(*puVar1 << 4,0x189,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
        *(undefined4 *)(iVar8 + -0x48) = uVar5;
      }
      piVar2 = (int *)(iVar8 + 0x140);
      thunk_FUN_0049a830(piVar2,4,uVar4,0x18c,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      uVar5 = thunk_FUN_0049a8d0(*piVar2 << 1,uVar4,0x18d,
                                 s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      *(undefined4 *)(iVar8 + 0x144) = uVar5;
      thunk_FUN_0049a740(uVar5,0x18e,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      *(undefined4 *)(iVar8 + 0x144) = 0;
      thunk_FUN_0049a830(iVar8 + 0x14c,0x18,uVar4,400,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      uVar5 = thunk_FUN_0049a8d0(*(int *)(iVar8 + 0x158) + *(int *)(iVar8 + 0x14c),uVar4,0x191,
                                 s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      *(undefined4 *)(iVar8 + 0x148) = uVar5;
      if ((*(uint *)(iVar8 + -0x4c) & 0x8600) == 0) {
        uVar6 = *puVar1;
      }
      else {
        uVar6 = *piVar2 * 3;
      }
      uVar5 = thunk_FUN_0049a380(uVar6 << 5,0x195,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      *(undefined4 *)(iVar8 + -0x44) = uVar5;
      *(uint *)(iVar8 + -0x38) = uVar6;
      iVar8 = iVar8 + 0x200;
      local_8 = local_8 + 1;
    } while (local_8 < param_2);
  }
  return;
}

