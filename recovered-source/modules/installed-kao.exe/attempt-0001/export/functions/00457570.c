/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00457570 FUN_00457570
 * Signature and identifiers may be inferred. Body: 00457570-004577b7
 * Decompiler message: 
 */

void FUN_00457570(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  int *piVar5;
  
  if (param_2 != 0) {
    piVar5 = (int *)(param_1 + 0x24);
    do {
      if (piVar5[0x5b] != 0) {
        thunk_FUN_0045ac80(piVar5[0x5b],1);
        thunk_FUN_0045b050(piVar5[0x5b]);
        thunk_FUN_0049a740(piVar5[0x5b],0x47b,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      }
      if (*piVar5 != 0) {
        uVar3 = 0;
        if (piVar5[0x35] != 0) {
          do {
            thunk_FUN_0049a740(*(undefined4 *)(*piVar5 + uVar3 * 4),0x47f,
                               s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
            uVar3 = uVar3 + 1;
          } while (uVar3 < (uint)piVar5[0x35]);
        }
        thunk_FUN_0049a740(*piVar5,0x480,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
        *piVar5 = 0;
      }
      thunk_FUN_0049a740(piVar5[5],0x483,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a740(piVar5[6],0x484,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      if (piVar5[10] != 0) {
        thunk_FUN_0049a740(piVar5[10],0x485,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      }
      thunk_FUN_0049a740(piVar5[0x3d],0x487,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a740(piVar5[0x3e],0x488,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      iVar2 = piVar5[0x35];
      if ((iVar2 != 0) && (iVar1 = piVar5[0x36], iVar1 != 0)) {
        if (iVar2 != 0) {
          puVar4 = (undefined4 *)(iVar1 + 0x54);
          do {
            thunk_FUN_0049a740(puVar4[-2],0x460,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
            thunk_FUN_0049a740(*puVar4,0x461,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
            thunk_FUN_0049a740(puVar4[2],0x462,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
            thunk_FUN_0049a740(puVar4[4],0x463,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
            thunk_FUN_0049a740(puVar4[6],0x465,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
            thunk_FUN_0049a740(puVar4[8],0x466,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
            puVar4 = puVar4 + 0x1f;
            iVar2 = iVar2 + -1;
          } while (iVar2 != 0);
        }
        thunk_FUN_0049a740(iVar1,0x46a,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      }
      if (param_3 != 0) {
        thunk_FUN_0049a740(piVar5[0x3c],0x48b,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      }
      if (piVar5[0x5e] != 0) {
        thunk_FUN_0042c470(piVar5[0x5e]);
        thunk_FUN_0049a740(piVar5[0x5e],0x48e,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      }
      if (piVar5[0x69] != 0) {
        thunk_FUN_0049a740(piVar5[0x69],0x490,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      }
      piVar5 = piVar5 + 0x80;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

