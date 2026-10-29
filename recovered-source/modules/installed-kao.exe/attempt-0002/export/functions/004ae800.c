/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004ae800 reviewed_ilt_target_004ae800
 * Signature and identifiers may be inferred. Body: 004ae800-004ae985
 * Decompiler message: 
 */

void reviewed_ilt_target_004ae800(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int *piVar7;
  int *piVar8;
  int iVar9;
  int iStack_4;
  
  if (DAT_004d2d48 == 1) {
    iVar4 = 0;
  }
  else {
    iVar4 = (DAT_004d2d48 != 2) + 1;
  }
  iStack_4 = 0;
  if (0 < DAT_006473c0 + -1) {
    piVar7 = &DAT_00645358;
    do {
      piVar7[-0x3d] = 1;
      piVar7[-0xd] = *piVar7;
      uVar5 = *piVar7 + 0x1fU >> 5;
      uVar6 = uVar5 * 4;
      if (0x20 < uVar6) {
        thunk_FUN_0042ec60(s_Too_many_bonues_in_level__i__cou_004e0178,iStack_4,uVar6);
      }
      piVar8 = piVar7 + -0x15;
      for (; uVar5 != 0; uVar5 = uVar5 - 1) {
        *piVar8 = -1;
        piVar8 = piVar8 + 1;
      }
      for (iVar2 = 0; iVar2 != 0; iVar2 = iVar2 + -1) {
        *(undefined1 *)piVar8 = 0xff;
        piVar8 = (int *)((int)piVar8 + 1);
      }
      piVar7[-4] = piVar7[1];
      uVar5 = piVar7[1] + 0x1fU >> 5;
      if (0x20 < uVar6) {
        thunk_FUN_0042ec60(s_Too_many_bonues_in_bonus__i__cou_004e0148,iStack_4,uVar5 << 2);
      }
      piVar8 = piVar7 + -0xc;
      for (; uVar5 != 0; uVar5 = uVar5 - 1) {
        *piVar8 = -1;
        piVar8 = piVar8 + 1;
      }
      for (iVar2 = 0; iVar2 != 0; iVar2 = iVar2 + -1) {
        *(undefined1 *)piVar8 = 0xff;
        piVar8 = (int *)((int)piVar8 + 1);
      }
      iVar2 = piVar7[iVar4 + -0x39];
      if (iVar2 == 0) {
        iVar9 = 0;
      }
      else {
        iVar9 = piVar7[iVar4 + -0x1e];
      }
      piVar7[-0x16] = iVar9;
      if (iVar2 == 0) {
        iVar3 = 0;
      }
      else {
        iVar3 = piVar7[iVar4 + -0x21];
      }
      piVar7[-0x17] = iVar3;
      if (iVar2 == 0) {
        iVar2 = 0;
      }
      else {
        iVar2 = piVar7[iVar4 + -0x24];
      }
      piVar7[-0x18] = iVar2;
      piVar7[-0x19] = piVar7[iVar4 + -0x27];
      piVar7[-0x1a] = piVar7[iVar4 + -0x2a];
      iVar1 = piVar7[iVar4 + -0x2d];
      piVar7[-0x1b] = iVar1;
      thunk_FUN_0042ebd0(s_Info__WorldMap_Debug_EnableAllBo_004e00d0,iStack_4,piVar7[-0x19],
                         piVar7[-0x1a],iVar1,iVar9,iVar3,iVar2,piVar7[iVar4 + -0x30],
                         piVar7[iVar4 + -0x33],piVar7[iVar4 + -0x36],piVar7[iVar4 + -0x39]);
      iStack_4 = iStack_4 + 1;
      piVar7 = piVar7 + 0x44;
    } while (iStack_4 < DAT_006473c0 + -1);
    DAT_006473d0 = 1;
    return;
  }
  DAT_006473d0 = 1;
  return;
}

