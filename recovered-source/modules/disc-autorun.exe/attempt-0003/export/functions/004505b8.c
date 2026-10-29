/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004505b8 FUN_004505b8
 * Signature and identifiers may be inferred. Body: 004505b8-00450b2a;00450b51-00450b66;00450b85-00450b8d
 * Decompiler message: 
 */

int FUN_004505b8(int param_1,byte param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  HPALETTE pHVar5;
  int *piVar6;
  int *piVar7;
  uint uVar8;
  HDC pHVar9;
  HDC pHVar10;
  undefined4 uVar11;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  byte bVar12;
  undefined4 *in_FS_OFFSET;
  int iVar13;
  int iVar14;
  int x1;
  int iVar15;
  int y1;
  DWORD DVar16;
  COLORREF CVar17;
  undefined4 uStack_60;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  int local_3c [4];
  RECT local_2c;
  int *local_1c;
  int *local_18;
  int *local_14;
  int *local_10;
  byte local_9;
  int local_8;
  
  local_9 = param_2;
  if ((param_2 == 2) && (*(byte *)(param_1 + 0x20) < 3)) {
    local_9 = 0;
  }
  iVar1 = *(int *)(param_1 + 0xc + (uint)local_9 * 4);
  if (iVar1 != -1) {
    return iVar1;
  }
  puStack_4c = (undefined1 *)0x4505fa;
  local_8 = param_1;
  iVar1 = (**(code **)(**(int **)(param_1 + 4) + 0x2c))();
  puStack_4c = (undefined1 *)0x450607;
  iVar2 = (**(code **)(**(int **)(local_8 + 4) + 0x20))();
  if (iVar1 == 0 && iVar2 == 0) {
    return -1;
  }
  puStack_4c = (undefined1 *)0x45061a;
  iVar1 = (**(code **)(**(int **)(local_8 + 4) + 0x2c))();
  iVar1 = iVar1 / (int)(uint)*(byte *)(local_8 + 0x20);
  puStack_4c = (undefined1 *)0x450633;
  iVar2 = (**(code **)(**(int **)(local_8 + 4) + 0x20))();
  uVar11 = extraout_ECX;
  if (*(int *)(local_8 + 8) == 0) {
    if (DAT_0047bb9c == (int *)0x0) {
      puStack_4c = (undefined1 *)0x450653;
      DAT_0047bb9c = FUN_004502b0((int *)&DAT_00450134,'\x01',extraout_ECX);
    }
    puStack_4c = (undefined1 *)0x450666;
    piVar3 = FUN_00450324((int)DAT_0047bb9c,iVar1,iVar2);
    *(int **)(local_8 + 8) = piVar3;
    uVar11 = extraout_ECX_00;
  }
  puStack_4c = (undefined1 *)0x450678;
  local_10 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',uVar11);
  puStack_50 = &LAB_00450b67;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_4c = &stack0xfffffffc;
  (**(code **)(*local_10 + 0x40))(local_10,iVar1);
  (**(code **)(*local_10 + 0x34))(local_10,iVar2);
  uStack_60 = 0x4506ad;
  FUN_0040ede8(0,0,iVar1,&local_2c.left,iVar2);
  iVar4 = FUN_0041c4a0(local_10);
  FUN_00417678(*(int **)(iVar4 + 0x14),0x8000000f);
  pHVar5 = (HPALETTE)(**(code **)(**(int **)(local_8 + 4) + 0x24))();
  pHVar5 = FUN_0041bcc4(pHVar5);
  (**(code **)(*local_10 + 0x38))(local_10,pHVar5);
  bVar12 = local_9;
  if (*(char *)(local_8 + 0x20) <= (char)local_9) {
    bVar12 = 0;
  }
  uStack_60 = 0x450703;
  FUN_0040ede8((uint)bVar12 * iVar1,0,(bVar12 + 1) * iVar1,local_3c,iVar2);
  if (local_9 != 0) {
    if (local_9 == 1) {
      local_18 = (int *)0x0;
      local_14 = (int *)0x0;
      uStack_60 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_60;
      local_18 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX_01);
      local_14 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX_02);
      (**(code **)(*local_14 + 8))(local_14,*(undefined4 *)(local_8 + 4));
      (**(code **)(*local_14 + 0x68))(local_14,1);
      if (*(byte *)(local_8 + 0x20) < 2) {
        (**(code **)(*local_18 + 8))(local_18,*(undefined4 *)(local_8 + 4));
        (**(code **)(*local_18 + 0x68))(local_18,1);
        iVar4 = FUN_0041c4a0(local_18);
        FUN_00417678(*(int **)(iVar4 + 0x14),0);
        (**(code **)(*local_18 + 0x40))(local_18,iVar1);
        uVar11 = FUN_0041c554((int)local_18);
        if ((char)uVar11 != '\0') {
          iVar4 = FUN_0041c4a0(local_18);
          FUN_00416ea8(*(int **)(iVar4 + 0xc),0xffffff,extraout_ECX_03);
          FUN_0041d26c(local_18,0);
          iVar4 = FUN_0041c4a0(local_18);
          FUN_00417678(*(int **)(iVar4 + 0x14),0xffffff);
        }
        FUN_0041d26c(local_18,1);
        piVar3 = (int *)FUN_0041c4a0(local_10);
        FUN_00417678((int *)piVar3[5],0x8000000f);
        FUN_00417a1c(piVar3,&local_2c);
        FUN_00417678((int *)piVar3[5],0x80000014);
        CVar17 = 0;
        pHVar9 = (HDC)FUN_00417f24(piVar3);
        SetTextColor(pHVar9,CVar17);
        CVar17 = 0xffffff;
        pHVar9 = (HDC)FUN_00417f24(piVar3);
        SetBkColor(pHVar9,CVar17);
        DVar16 = 0xe20746;
        y1 = 0;
        x1 = 0;
        piVar6 = (int *)FUN_0041c4a0(local_18);
        pHVar9 = (HDC)FUN_00417f24(piVar6);
        iVar14 = 1;
        iVar13 = 1;
        iVar4 = iVar1;
        iVar15 = iVar2;
        pHVar10 = (HDC)FUN_00417f24(piVar3);
        BitBlt(pHVar10,iVar13,iVar14,iVar4,iVar15,pHVar9,x1,y1,DVar16);
        FUN_00417678((int *)piVar3[5],0x80000010);
        CVar17 = 0;
        pHVar9 = (HDC)FUN_00417f24(piVar3);
        SetTextColor(pHVar9,CVar17);
        CVar17 = 0xffffff;
        pHVar9 = (HDC)FUN_00417f24(piVar3);
        SetBkColor(pHVar9,CVar17);
        DVar16 = 0xe20746;
        iVar14 = 0;
        iVar13 = 0;
        piVar6 = (int *)FUN_0041c4a0(local_18);
        pHVar9 = (HDC)FUN_00417f24(piVar6);
        iVar15 = 0;
        iVar4 = 0;
        pHVar10 = (HDC)FUN_00417f24(piVar3);
        BitBlt(pHVar10,iVar4,iVar15,iVar1,iVar2,pHVar9,iVar13,iVar14,DVar16);
      }
      else {
        local_1c = (int *)FUN_0041c4a0(local_10);
        piVar3 = local_3c;
        piVar6 = (int *)FUN_0041c4a0(local_14);
        FUN_004178e8(local_1c,&local_2c.left,piVar6,piVar3);
        FUN_0041d26c(local_18,1);
        (**(code **)(*local_18 + 0x40))(local_18,iVar1);
        (**(code **)(*local_18 + 0x34))(local_18,iVar2);
        iVar4 = FUN_0041c4a0(local_14);
        FUN_00417678(*(int **)(iVar4 + 0x14),0xffffff);
        piVar3 = local_3c;
        piVar6 = (int *)FUN_0041c4a0(local_14);
        piVar7 = (int *)FUN_0041c4a0(local_18);
        FUN_004178e8(piVar7,&local_2c.left,piVar6,piVar3);
        FUN_00417678((int *)local_1c[5],0x80000014);
        pHVar9 = (HDC)FUN_00417f24(local_1c);
        SetTextColor(pHVar9,0);
        SetBkColor(pHVar9,0xffffff);
        DVar16 = 0xe20746;
        iVar15 = 0;
        iVar4 = 0;
        piVar3 = (int *)FUN_0041c4a0(local_18);
        pHVar10 = (HDC)FUN_00417f24(piVar3);
        BitBlt(pHVar9,0,0,iVar1,iVar2,pHVar10,iVar4,iVar15,DVar16);
        iVar4 = FUN_0041c4a0(local_14);
        FUN_00417678(*(int **)(iVar4 + 0x14),0x808080);
        piVar3 = local_3c;
        piVar6 = (int *)FUN_0041c4a0(local_14);
        piVar7 = (int *)FUN_0041c4a0(local_18);
        FUN_004178e8(piVar7,&local_2c.left,piVar6,piVar3);
        FUN_00417678((int *)local_1c[5],0x80000010);
        pHVar9 = (HDC)FUN_00417f24(local_1c);
        SetTextColor(pHVar9,0);
        SetBkColor(pHVar9,0xffffff);
        DVar16 = 0xe20746;
        iVar15 = 0;
        iVar4 = 0;
        piVar3 = (int *)FUN_0041c4a0(local_18);
        pHVar10 = (HDC)FUN_00417f24(piVar3);
        BitBlt(pHVar9,0,0,iVar1,iVar2,pHVar10,iVar4,iVar15,DVar16);
        uVar11 = FUN_004169e8(*(uint *)(local_8 + 0x1c));
        iVar4 = FUN_0041c4a0(local_14);
        FUN_00417678(*(int **)(iVar4 + 0x14),uVar11);
        piVar3 = local_3c;
        piVar6 = (int *)FUN_0041c4a0(local_14);
        piVar7 = (int *)FUN_0041c4a0(local_18);
        FUN_004178e8(piVar7,&local_2c.left,piVar6,piVar3);
        FUN_00417678((int *)local_1c[5],0x8000000f);
        pHVar9 = (HDC)FUN_00417f24(local_1c);
        SetTextColor(pHVar9,0);
        SetBkColor(pHVar9,0xffffff);
        DVar16 = 0xe20746;
        iVar15 = 0;
        iVar4 = 0;
        piVar3 = (int *)FUN_0041c4a0(local_18);
        pHVar10 = (HDC)FUN_00417f24(piVar3);
        BitBlt(pHVar9,0,0,iVar1,iVar2,pHVar10,iVar4,iVar15,DVar16);
      }
      *in_FS_OFFSET = uStack_60;
      FUN_00402e44(local_14);
      iVar1 = FUN_00402e44(local_18);
      return iVar1;
    }
    if (1 < (byte)(local_9 - 2)) goto LAB_00450b51;
  }
  piVar3 = local_3c;
  piVar6 = (int *)FUN_0041c4a0(*(int **)(local_8 + 4));
  uStack_60 = 0x45072d;
  piVar7 = (int *)FUN_0041c4a0(local_10);
  FUN_004178e8(piVar7,&local_2c.left,piVar6,piVar3);
  if (*(char *)(*(int *)(local_8 + 4) + 0x30) == '\x01') {
    uVar8 = FUN_0045025c(*(int **)(local_8 + 8),local_10,*(int *)(local_8 + 0x1c));
    *(uint *)(local_8 + 0xc + (uint)local_9 * 4) = uVar8;
  }
  else {
    uVar8 = FUN_0045025c(*(int **)(local_8 + 8),local_10,0x20000000);
    *(uint *)(local_8 + 0xc + (uint)local_9 * 4) = uVar8;
  }
LAB_00450b51:
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &DAT_00450b6e;
  puStack_50 = (undefined1 *)0x450b66;
  iVar1 = FUN_00402e44(local_10);
  return iVar1;
}

