/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402775 thunk_FUN_004af120
 * Signature and identifiers may be inferred. Body: 00402775-00402779
 * Decompiler message: 
 */

undefined4 thunk_FUN_004af120(int param_1)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  int *piVar9;
  uint uVar10;
  undefined4 uVar11;
  char *pcVar12;
  int *piVar13;
  char *pcVar14;
  int *piVar15;
  bool bVar16;
  uint uStack_74;
  int iStack_6c;
  int aiStack_60 [4];
  int iStack_50;
  ushort uStack_4c;
  ushort uStack_4a;
  undefined2 uStack_44;
  undefined2 uStack_42;
  char acStack_40 [64];
  
  if (DAT_00644f70 == param_1) {
    return 1;
  }
  thunk_FUN_00448530();
  thunk_FUN_0042ebd0(s_WorldMap_LoadState_Local__slot___004e0370,param_1,DAT_00644f70);
  if (DAT_00644f70 == param_1) {
    uVar11 = 1;
    goto LAB_004af5d3;
  }
  uVar6 = 0xffffffff;
  DAT_00644f70 = -1;
  if (param_1 == 0) {
    pcVar12 = s_current_sav_004e01c8;
    do {
      pcVar14 = pcVar12;
      if (uVar6 == 0) break;
      uVar6 = uVar6 - 1;
      pcVar14 = pcVar12 + 1;
      cVar1 = *pcVar12;
      pcVar12 = pcVar14;
    } while (cVar1 != '\0');
    uVar6 = ~uVar6;
    pcVar12 = pcVar14 + -uVar6;
    pcVar14 = acStack_40;
    for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
      *(undefined4 *)pcVar14 = *(undefined4 *)pcVar12;
      pcVar12 = pcVar12 + 4;
      pcVar14 = pcVar14 + 4;
    }
    for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
      *pcVar14 = *pcVar12;
      pcVar12 = pcVar12 + 1;
      pcVar14 = pcVar14 + 1;
    }
  }
  else {
    FUN_004b364e(acStack_40,s_kao_i_sav_004e01bc,param_1);
  }
  iVar2 = FUN_004b4199(acStack_40,&DAT_004d30f8);
  if (iVar2 == 0) {
LAB_004af216:
    thunk_FUN_0042ebd0(s_File_not_found____s___004e0328,acStack_40);
  }
  else {
    uVar6 = thunk_FUN_0042ee80(iVar2);
    piVar3 = (int *)thunk_FUN_0049a380(uVar6,0x56,s_c__tate_tatuator_denis_ainc_Back_004e0344);
    if ((uVar6 == 0) || (iVar4 = FUN_004b53bc(piVar3,uVar6,1,iVar2), iVar4 != 0)) {
      bVar16 = true;
    }
    else {
      bVar16 = false;
    }
    FUN_004b40cc(iVar2);
    if (!bVar16) goto LAB_004af216;
    if (((uVar6 & 3) == 0) && (0x20 < uVar6)) {
      iVar2 = thunk_FUN_004aec70(piVar3,uVar6 >> 2);
      piVar5 = piVar3;
      piVar9 = aiStack_60;
      for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
        *piVar9 = *piVar5;
        piVar5 = piVar5 + 1;
        piVar9 = piVar9 + 1;
      }
      iVar4 = 4;
      bVar16 = true;
      piVar5 = aiStack_60;
      piVar9 = (int *)s__kao__Save_Game_004e01a8;
      do {
        if (iVar4 == 0) break;
        iVar4 = iVar4 + -1;
        bVar16 = *piVar5 == *piVar9;
        piVar5 = piVar5 + 1;
        piVar9 = piVar9 + 1;
      } while (bVar16);
      uVar7 = (uint)uStack_4a;
      piVar5 = piVar3 + 8;
      if ((((bVar16 == false) || (iVar2 != 0)) || ((uStack_4c & 0x1fff) != DAT_006473c0)) ||
         ((iStack_50 != 4 || ((int)DAT_006473c0 <= (int)uVar7)))) {
        thunk_FUN_0049a740(piVar3,0x422,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
        thunk_FUN_0042ebd0(s_invalid_magic__i_wrong_chksum__i_004e021c,bVar16,iVar2,
                           (uStack_4c & 0x1fff) != DAT_006473c0,iStack_50 != 4,
                           (int)DAT_006473c0 <= (int)uVar7);
      }
      else {
        DAT_004d2d48 = 1 << (byte)(uStack_4c >> 0xe);
        DAT_00644f74 = (undefined1)((ushort)uStack_42 >> 8);
        DAT_00647344 = (undefined1)uStack_42;
        uStack_74 = 0x20;
        DAT_00647340 = uStack_4c >> 0xd & 1;
        DAT_00644dd8._0_2_ = uStack_44;
        iStack_6c = 0;
        DAT_006473c4 = uVar7;
        if (0 < (int)DAT_006473c0) {
          piVar9 = &DAT_006452f4;
          do {
            if (uVar6 < uStack_74 + 0x24) {
              thunk_FUN_0049a740(piVar3,0x43a,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
              thunk_FUN_0042ebd0(s_out_of_buffer_reading__1__004e02e8);
              goto LAB_004af5d1;
            }
            piVar9[-0x24] = *piVar5;
            *piVar9 = piVar5[1];
            piVar9[-1] = piVar5[2];
            piVar9[-2] = piVar5[3];
            piVar9[3] = piVar5[4];
            piVar9[2] = piVar5[5];
            piVar9[1] = piVar5[6];
            piVar9[0xc] = piVar5[7];
            iVar2 = piVar5[8];
            piVar5 = piVar5 + 9;
            piVar9[0x15] = iVar2;
            uVar10 = piVar9[0xc] + 0x1fU >> 5;
            uVar7 = iVar2 + 0x1fU >> 5;
            if (0x20 < uVar10 * 4) {
              thunk_FUN_0049a740(piVar3,0x44e,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
              thunk_FUN_0042ebd0(s_l__too_many_bonuses__004e02cc);
              goto LAB_004af5d1;
            }
            if (0x20 < uVar7 * 4) {
              thunk_FUN_0049a740(piVar3,0x44f,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
              thunk_FUN_0042ebd0(s_x__too_many_bonuses__004e02b0);
              goto LAB_004af5d1;
            }
            uStack_74 = uStack_74 + 0x24 + uVar7 * 4 + uVar10 * 4;
            if (uVar6 < uStack_74) {
              thunk_FUN_0049a740(piVar3,0x452,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
              thunk_FUN_0042ebd0(s_out_of_buffer_reading__2__004e0290);
              goto LAB_004af5d1;
            }
            piVar13 = piVar5;
            piVar15 = piVar9 + 4;
            for (uVar8 = uVar10; uVar8 != 0; uVar8 = uVar8 - 1) {
              *piVar15 = *piVar13;
              piVar13 = piVar13 + 1;
              piVar15 = piVar15 + 1;
            }
            for (iVar2 = 0; iVar2 != 0; iVar2 = iVar2 + -1) {
              *(char *)piVar15 = (char)*piVar13;
              piVar13 = (int *)((int)piVar13 + 1);
              piVar15 = (int *)((int)piVar15 + 1);
            }
            piVar13 = piVar5 + uVar10;
            piVar15 = piVar9 + 0xd;
            for (uVar8 = uVar7; uVar8 != 0; uVar8 = uVar8 - 1) {
              *piVar15 = *piVar13;
              piVar13 = piVar13 + 1;
              piVar15 = piVar15 + 1;
            }
            piVar5 = piVar5 + uVar10 + uVar7;
            for (iVar2 = 0; iVar2 != 0; iVar2 = iVar2 + -1) {
              *(char *)piVar15 = (char)*piVar13;
              piVar13 = (int *)((int)piVar13 + 1);
              piVar15 = (int *)((int)piVar15 + 1);
            }
            iStack_6c = iStack_6c + 1;
            piVar9 = piVar9 + 0x44;
          } while (iStack_6c < (int)DAT_006473c0);
        }
        if (uStack_74 + 0x14 <= uVar6) {
          piVar9 = &DAT_00647350;
          for (iVar2 = 5; iVar2 != 0; iVar2 = iVar2 + -1) {
            *piVar9 = *piVar5;
            piVar5 = piVar5 + 1;
            piVar9 = piVar9 + 1;
          }
          thunk_FUN_0049a740(piVar3,0x460,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
          uVar11 = 1;
          DAT_006473d0 = 0;
          DAT_00644f70 = param_1;
          DAT_00645224 = 1;
          goto LAB_004af5d3;
        }
        thunk_FUN_0049a740(piVar3,0x45d,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
        thunk_FUN_0042ebd0(s_out_of_buffer_reading__3__004e0308);
      }
    }
    else {
      thunk_FUN_0049a740(piVar3,0x40f,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
      thunk_FUN_0042ebd0(s_Read_Error__ret__i__sz___i__size_004e01d8,acStack_40,uVar6,0x20);
    }
  }
LAB_004af5d1:
  uVar11 = 0;
LAB_004af5d3:
  thunk_FUN_00448550();
  thunk_FUN_00448590(uVar11);
  return uVar11;
}

