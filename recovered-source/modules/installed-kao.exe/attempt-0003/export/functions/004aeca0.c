/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004aeca0 FUN_004aeca0
 * Signature and identifiers may be inferred. Body: 004aeca0-004aeffc
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_004aeca0(int param_1)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  char *pcVar11;
  int *piVar12;
  char *pcVar13;
  int *piVar14;
  int local_6c;
  uint local_68;
  int local_60;
  char local_5c [4];
  char local_58 [4];
  char local_54 [4];
  undefined4 local_50;
  uint local_4c;
  undefined4 local_48;
  undefined2 local_44;
  undefined1 local_42;
  undefined1 local_41;
  char local_40 [64];
  
  if (param_1 == 0) {
    uVar5 = 0xffffffff;
    pcVar11 = s_current_sav_004e01c8;
    do {
      pcVar13 = pcVar11;
      if (uVar5 == 0) break;
      uVar5 = uVar5 - 1;
      pcVar13 = pcVar11 + 1;
      cVar1 = *pcVar11;
      pcVar11 = pcVar13;
    } while (cVar1 != '\0');
    uVar5 = ~uVar5;
    pcVar11 = pcVar13 + -uVar5;
    pcVar13 = local_40;
    for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
      *(undefined4 *)pcVar13 = *(undefined4 *)pcVar11;
      pcVar11 = pcVar11 + 4;
      pcVar13 = pcVar13 + 4;
    }
    for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
      *pcVar13 = *pcVar11;
      pcVar11 = pcVar11 + 1;
      pcVar13 = pcVar13 + 1;
    }
  }
  else {
    FUN_004b364e(local_40,s_kao_i_sav_004e01bc,param_1);
  }
  uVar6 = 0xffffffff;
  uVar5 = 0x34;
  pcVar11 = local_40;
  do {
    pcVar13 = pcVar11;
    if (uVar6 == 0) break;
    uVar6 = uVar6 - 1;
    pcVar13 = pcVar11 + 1;
    cVar1 = *pcVar11;
    pcVar11 = pcVar13;
  } while (cVar1 != '\0');
  uVar6 = ~uVar6;
  pcVar11 = pcVar13 + -uVar6;
  pcVar13 = &DAT_00644f7c + param_1 * 0x44;
  for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
    *(undefined4 *)pcVar13 = *(undefined4 *)pcVar11;
    pcVar11 = pcVar11 + 4;
    pcVar13 = pcVar13 + 4;
  }
  local_68 = 0x34;
  for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
    *pcVar13 = *pcVar11;
    pcVar11 = pcVar11 + 1;
    pcVar13 = pcVar13 + 1;
  }
  if (0 < DAT_006473c0) {
    piVar2 = &DAT_00645324;
    iVar8 = DAT_006473c0;
    do {
      piVar3 = piVar2 + 9;
      iVar9 = *piVar2;
      piVar2 = piVar2 + 0x44;
      iVar8 = iVar8 + -1;
      uVar5 = uVar5 + 0x24 + ((*piVar3 + 0x1fU >> 5) + (iVar9 + 0x1fU >> 5)) * 4;
      local_68 = uVar5;
    } while (iVar8 != 0);
  }
  piVar2 = (int *)thunk_FUN_0049a540(local_68,0x3a1,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
  local_60._0_1_ = s__kao__Save_Game_004e01a8[0];
  local_60._1_1_ = s__kao__Save_Game_004e01a8[1];
  local_60._2_1_ = s__kao__Save_Game_004e01a8[2];
  local_60._3_1_ = s__kao__Save_Game_004e01a8[3];
  local_58[0] = s__kao__Save_Game_004e01a8[8];
  local_58[1] = s__kao__Save_Game_004e01a8[9];
  local_58[2] = s__kao__Save_Game_004e01a8[10];
  local_58[3] = s__kao__Save_Game_004e01a8[0xb];
  local_5c[0] = s__kao__Save_Game_004e01a8[4];
  local_5c[1] = s__kao__Save_Game_004e01a8[5];
  local_5c[2] = s__kao__Save_Game_004e01a8[6];
  local_5c[3] = s__kao__Save_Game_004e01a8[7];
  local_54[0] = s__kao__Save_Game_004e01a8[0xc];
  local_54[1] = s__kao__Save_Game_004e01a8[0xd];
  local_54[2] = s__kao__Save_Game_004e01a8[0xe];
  local_54[3] = s__kao__Save_Game_004e01a8[0xf];
  local_41 = DAT_00644f74;
  local_44 = (undefined2)DAT_00644dd8;
  local_42 = DAT_00647344;
  uVar4 = ((byte)DAT_00647340 & 1) << 0xd |
          ((ushort)local_4c ^ ((ushort)DAT_006473c0 ^ (ushort)local_4c) & 0x1fff) & 0xdfff;
  local_48 = 0;
  local_50 = 4;
  if (DAT_004d2d48 == 1) {
    local_4c = CONCAT22((undefined2)DAT_006473c4,uVar4) & 0xffff3fff;
  }
  else if (DAT_004d2d48 == 2) {
    local_4c = CONCAT22((undefined2)DAT_006473c4,uVar4) & 0xffff3fff | 0x4000;
  }
  else {
    local_4c = CONCAT22((undefined2)DAT_006473c4,uVar4) & 0xffff3fff | 0x8000;
  }
  piVar3 = piVar2 + 8;
  piVar10 = &local_60;
  piVar12 = piVar2;
  for (iVar8 = 8; iVar8 != 0; iVar8 = iVar8 + -1) {
    *piVar12 = *piVar10;
    piVar10 = piVar10 + 1;
    piVar12 = piVar12 + 1;
  }
  local_6c = 0;
  if (0 < DAT_006473c0) {
    piVar10 = &DAT_006452f4;
    do {
      *piVar3 = piVar10[-0x24];
      piVar3[1] = *piVar10;
      piVar3[2] = piVar10[-1];
      piVar3[3] = piVar10[-2];
      piVar3[4] = piVar10[3];
      piVar3[5] = piVar10[2];
      piVar3[6] = piVar10[1];
      piVar3[7] = piVar10[0xc];
      piVar3[8] = piVar10[0x15];
      piVar3 = piVar3 + 9;
      uVar5 = piVar10[0xc] + 0x1fU >> 5;
      piVar14 = piVar3 + uVar5;
      piVar12 = piVar10 + 4;
      for (; uVar5 != 0; uVar5 = uVar5 - 1) {
        *piVar3 = *piVar12;
        piVar12 = piVar12 + 1;
        piVar3 = piVar3 + 1;
      }
      for (iVar8 = 0; iVar8 != 0; iVar8 = iVar8 + -1) {
        *(char *)piVar3 = (char)*piVar12;
        piVar12 = (int *)((int)piVar12 + 1);
        piVar3 = (int *)((int)piVar3 + 1);
      }
      piVar12 = piVar10 + 0xd;
      uVar5 = piVar10[0x15] + 0x1fU >> 5;
      piVar3 = piVar14 + uVar5;
      piVar10 = piVar10 + 0x44;
      for (; uVar5 != 0; uVar5 = uVar5 - 1) {
        *piVar14 = *piVar12;
        piVar12 = piVar12 + 1;
        piVar14 = piVar14 + 1;
      }
      for (iVar8 = 0; iVar8 != 0; iVar8 = iVar8 + -1) {
        *(char *)piVar14 = (char)*piVar12;
        piVar12 = (int *)((int)piVar12 + 1);
        piVar14 = (int *)((int)piVar14 + 1);
      }
      local_6c = local_6c + 1;
    } while (local_6c < DAT_006473c0);
  }
  iVar8 = 0;
  piVar10 = &DAT_00647350;
  for (iVar9 = 5; iVar9 != 0; iVar9 = iVar9 + -1) {
    *piVar3 = *piVar10;
    piVar10 = piVar10 + 1;
    piVar3 = piVar3 + 1;
  }
  piVar3 = piVar2;
  for (uVar5 = local_68 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
    iVar9 = *piVar3;
    piVar3 = piVar3 + 1;
    iVar8 = iVar8 + iVar9;
  }
  piVar2[6] = -iVar8;
  iVar8 = FUN_004b4199(local_40,&DAT_004dee20);
  if (iVar8 == 0) {
    iVar9 = 0;
  }
  else {
    if ((local_68 == 0) || (iVar9 = FUN_004b3eeb(piVar2,local_68,1,iVar8), iVar9 != 0)) {
      iVar9 = 1;
    }
    else {
      iVar9 = 0;
    }
    FUN_004b40cc(iVar8);
  }
  thunk_FUN_0049a740(piVar2,0x3da,s_C__Tate_Tatuator_denis_asrc_Worl_004e0090);
  (&DAT_00644f78)[param_1 * 0x11] = (uint)(iVar9 == 0);
  if (0 < param_1) {
    if (iVar9 == 0) {
      DAT_00644f70 = 0;
      return 0;
    }
    _DAT_006473d4 = 0;
  }
  if (iVar9 == 0) {
    DAT_00644f70 = 0;
    return 0;
  }
  DAT_00644f70 = param_1;
  return iVar9;
}

