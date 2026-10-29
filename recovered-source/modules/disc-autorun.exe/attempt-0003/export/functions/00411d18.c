/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00411d18 FUN_00411d18
 * Signature and identifiers may be inferred. Body: 00411d18-00411e32;00411e8c-00411ea3;00411eca-00411ed0
 * Decompiler message: 
 */

void FUN_00411d18(void)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 uVar6;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  if (DAT_0047d618 == (code *)0x0) {
    return;
  }
  puStack_20 = (undefined1 *)0x411d38;
  FUN_0040c344(DAT_0047d614);
  puStack_24 = &LAB_00411ec3;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_2c = (undefined1 *)0x411d50;
  puStack_20 = &stack0xfffffffc;
  piVar1 = (int *)FUN_0040fc20(DAT_0047d62c);
  puStack_30 = &LAB_00411ea4;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  if (piVar1[2] < 1) {
    *in_FS_OFFSET = uStack_34;
    puStack_2c = &LAB_00411eab;
    puStack_30 = (undefined1 *)0x411ea3;
    FUN_0040fc84(DAT_0047d62c);
    return;
  }
  puStack_38 = (undefined1 *)0x411d76;
  puStack_2c = &stack0xfffffffc;
  FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',extraout_ECX);
  puStack_3c = &LAB_00411e85;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  puStack_44 = (undefined1 *)0x411d93;
  puStack_38 = &stack0xfffffffc;
  piVar2 = (int *)FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',
                               extraout_ECX_00);
  puStack_48 = &LAB_00411e33;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  iVar8 = 0;
  puStack_44 = &stack0xfffffffc;
  do {
    while( true ) {
      if (piVar1[2] <= iVar8) {
        *in_FS_OFFSET = uStack_4c;
        puStack_44 = &LAB_00411e3a;
        puStack_48 = (undefined1 *)0x411e32;
        FUN_00402e44(piVar2);
        return;
      }
      piVar3 = (int *)FUN_0040f860(piVar1,iVar8);
      iVar4 = (*DAT_0047d618)(piVar3[4]);
      uVar6 = extraout_ECX_01;
      uVar7 = extraout_EDX;
      if (iVar4 == 0) break;
LAB_00411dd4:
      if (iVar4 != 0) {
        iVar4 = FUN_00411bd0(iVar4,(char *)piVar3[5]);
        FUN_0040d770((int *)piVar3[1],(undefined4 *)piVar3[3],iVar4);
        uVar6 = extraout_ECX_03;
        uVar7 = extraout_EDX_01;
      }
      FUN_00411c98(piVar3[1],uVar7,uVar6,(int)&stack0xfffffffc);
      FUN_0040f750(piVar1,iVar8);
      FUN_00402e44(piVar3);
    }
    uVar5 = FUN_0040d6fc((int *)piVar3[1],(undefined4 *)piVar3[3]);
    uVar6 = extraout_ECX_02;
    uVar7 = extraout_EDX_00;
    if (uVar5 != 0) goto LAB_00411dd4;
    FUN_00411cd0(piVar3[1],extraout_EDX_00,extraout_ECX_02,(int)&stack0xfffffffc);
    iVar8 = iVar8 + 1;
  } while( true );
}

