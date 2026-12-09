/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438270 FUN_00438270
 * Signature and identifiers may be inferred. Body: 00438270-004383fa;0043843f-00438486
 * Decompiler message: 
 */

void FUN_00438270(int *param_1,int param_2,int *param_3,int param_4)

{
  bool bVar1;
  int *piVar2;
  HDC pHVar3;
  HIMAGELIST p_Var4;
  HBITMAP hbmMask;
  HBITMAP hbmImage;
  BOOL BVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 uVar6;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar7;
  undefined4 *in_FS_OFFSET;
  int iVar8;
  int iVar9;
  int iVar10;
  UINT UVar11;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 *local_1c;
  undefined4 *local_18;
  int *local_14;
  int *local_10;
  int local_c;
  int *local_8;
  
  puStack_28 = &stack0xfffffffc;
  local_1c = (undefined4 *)0x0;
  local_18 = (undefined4 *)0x0;
  puStack_2c = &LAB_00438487;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined1 *)0x43829d;
  local_8 = param_1;
  bVar1 = FUN_00437d5c((int)param_1);
  uVar6 = extraout_ECX;
  uVar7 = extraout_EDX;
  if (bVar1) {
    puStack_34 = (undefined1 *)0x4382af;
    FUN_00438adc((int)local_8,param_3);
    puStack_34 = (undefined1 *)0x4382bc;
    local_c = FUN_00438130(local_8,param_3,param_4);
    if (local_c != -1) {
      puStack_38 = &LAB_00438438;
      uStack_3c = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_3c;
      puStack_40 = (undefined1 *)0x4382e3;
      puStack_34 = &stack0xfffffffc;
      local_10 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX_00);
      puStack_44 = &LAB_00438418;
      uStack_48 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_48;
      puStack_4c = (undefined1 *)0x438302;
      puStack_40 = &stack0xfffffffc;
      (**(code **)(*local_10 + 0x34))(local_10,local_8[9]);
      puStack_4c = (undefined1 *)0x438310;
      (**(code **)(*local_10 + 0x40))(local_10,local_8[10]);
      puStack_4c = (undefined1 *)0x43831c;
      local_14 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX_01);
      puStack_50 = &LAB_004383fb;
      uStack_54 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_54;
      puStack_4c = &stack0xfffffffc;
      FUN_0041d26c(local_14,1);
      (**(code **)(*local_14 + 0x34))(local_14,local_8[9]);
      (**(code **)(*local_14 + 0x40))(local_14,local_8[10]);
      UVar11 = 0;
      iVar10 = 0;
      iVar9 = 0;
      piVar2 = (int *)FUN_0041c4a0(local_10);
      pHVar3 = (HDC)FUN_00417f24(piVar2);
      iVar8 = local_c;
      p_Var4 = (HIMAGELIST)FUN_00437f30(local_8);
      ImageList_Draw(p_Var4,iVar8,pHVar3,iVar9,iVar10,UVar11);
      UVar11 = 0x10;
      iVar10 = 0;
      iVar9 = 0;
      piVar2 = (int *)FUN_0041c4a0(local_14);
      pHVar3 = (HDC)FUN_00417f24(piVar2);
      iVar8 = local_c;
      p_Var4 = (HIMAGELIST)FUN_00437f30(local_8);
      ImageList_Draw(p_Var4,iVar8,pHVar3,iVar9,iVar10,UVar11);
      hbmMask = (HBITMAP)(**(code **)(*local_14 + 0x60))();
      hbmImage = (HBITMAP)(**(code **)(*local_10 + 0x60))();
      p_Var4 = (HIMAGELIST)FUN_00437f30(local_8);
      BVar5 = ImageList_Replace(p_Var4,param_2,hbmImage,hbmMask);
      if (BVar5 == 0) {
        FUN_0040545c((undefined4 *)PTR_PTR_0047ca9c,(int *)&local_18);
        piVar2 = FUN_0040b074((int *)&DAT_0040e188,'\x01',local_18);
        FUN_0040359c(piVar2);
      }
      *in_FS_OFFSET = uStack_54;
      puStack_4c = &LAB_00438402;
      puStack_50 = (undefined1 *)0x4383fa;
      FUN_00402e44(local_14);
      return;
    }
    puStack_34 = (undefined1 *)0x43844c;
    FUN_0040545c((undefined4 *)PTR_PTR_0047ca9c,(int *)&local_1c);
    puStack_34 = (undefined1 *)0x43845b;
    piVar2 = FUN_0040b074((int *)&DAT_0040e188,'\x01',local_1c);
    puStack_34 = (undefined1 *)0x438460;
    FUN_0040359c(piVar2);
    uVar6 = extraout_ECX_02;
    uVar7 = extraout_EDX_00;
  }
  puStack_34 = (undefined1 *)0x43846c;
  FUN_00403020(local_8,uVar7,uVar6);
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0043848e;
  puStack_2c = (undefined1 *)0x438486;
  FUN_00403b0c((int *)&local_1c,2);
  return;
}

