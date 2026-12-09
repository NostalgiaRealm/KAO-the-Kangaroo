/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00419590 FUN_00419590
 * Signature and identifiers may be inferred. Body: 00419590-004196a3;004196c8-004196d1
 * Decompiler message: 
 */

undefined1 FUN_00419590(int *param_1,int *param_2)

{
  bool bVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  uint uVar8;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  if (param_2 != (int *)0x0) {
    puStack_20 = (undefined1 *)0x4195a8;
    iVar4 = FUN_00402d8c(param_1);
    puStack_20 = (undefined1 *)0x4195b1;
    iVar5 = FUN_00402d8c(param_2);
    if (iVar4 == iVar5) {
      bVar1 = true;
      goto LAB_004195bb;
    }
  }
  bVar1 = false;
LAB_004195bb:
  puStack_20 = (undefined1 *)0x4195c5;
  cVar2 = (**(code **)(*param_1 + 0x1c))();
  if (cVar2 == '\0') {
    puStack_20 = (undefined1 *)0x4195d0;
    cVar2 = (**(code **)(*param_2 + 0x1c))();
    if (cVar2 == '\0') {
      if (!bVar1) {
        return 0;
      }
      puStack_20 = (undefined1 *)0x41960e;
      piVar6 = (int *)FUN_00402e14((int *)&PTR_reviewed_launcher_004117c4_0040e794,'\x01',
                                   extraout_ECX);
      puStack_24 = &LAB_004196c1;
      uStack_28 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_28;
      puStack_2c = (undefined1 *)0x419629;
      puStack_20 = &stack0xfffffffc;
      (**(code **)(*param_1 + 0x44))(param_1,piVar6);
      puStack_2c = (undefined1 *)0x419635;
      piVar7 = (int *)FUN_00402e14((int *)&PTR_reviewed_launcher_004117c4_0040e794,'\x01',
                                   extraout_ECX_00);
      puStack_30 = &LAB_004196a4;
      uStack_34 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_34;
      puStack_2c = &stack0xfffffffc;
      (**(code **)(*param_2 + 0x44))(param_2,piVar7);
      iVar4 = FUN_0041139c(piVar6);
      iVar5 = FUN_0041139c(piVar7);
      if (iVar4 == iVar5) {
        uVar8 = FUN_0041139c(piVar6);
        FUN_00407ee0((int *)piVar6[1],(int *)piVar7[1],uVar8);
      }
      *in_FS_OFFSET = uStack_34;
      puStack_2c = &LAB_004196ab;
      puStack_30 = (undefined1 *)0x4196a3;
      uVar3 = FUN_00402e44(piVar7);
      return uVar3;
    }
  }
  puStack_20 = (undefined1 *)0x4195db;
  cVar2 = (**(code **)(*param_1 + 0x1c))();
  if (cVar2 != '\0') {
    puStack_20 = (undefined1 *)0x4195e6;
    cVar2 = (**(code **)(*param_2 + 0x1c))();
    if (cVar2 != '\0') {
      return 1;
    }
  }
  return 0;
}

