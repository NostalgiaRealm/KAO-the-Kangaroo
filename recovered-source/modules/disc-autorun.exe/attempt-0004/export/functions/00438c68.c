/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438c68 FUN_00438c68
 * Signature and identifiers may be inferred. Body: 00438c68-00438d26;00438d4b-00438d54
 * Decompiler message: 
 */

undefined1 FUN_00438c68(int *param_1,int *param_2)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar6;
  undefined4 extraout_ECX_01;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  if (param_2 != (int *)0x0) {
    puStack_20 = (undefined1 *)0x438c80;
    iVar2 = FUN_0043824c(param_1);
    puStack_20 = (undefined1 *)0x438c89;
    iVar3 = FUN_0043824c(param_2);
    if (iVar2 == iVar3) {
      puStack_20 = (undefined1 *)0x438c9d;
      iVar2 = FUN_0043824c(param_1);
      uVar6 = extraout_ECX;
      if (iVar2 == 0) {
        puStack_20 = (undefined1 *)0x438ca8;
        iVar2 = FUN_0043824c(param_2);
        uVar6 = extraout_ECX_00;
        if (iVar2 == 0) {
          return 1;
        }
      }
      puStack_20 = (undefined1 *)0x438cc1;
      piVar4 = (int *)FUN_00402e14((int *)&PTR_reviewed_launcher_004117c4_0040e794,'\x01',uVar6);
      puStack_24 = &LAB_00438d44;
      uStack_28 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_28;
      puStack_2c = (undefined1 *)0x438cdc;
      puStack_20 = &stack0xfffffffc;
      FUN_004391a8(param_1,(int)piVar4);
      puStack_2c = (undefined1 *)0x438ce8;
      piVar5 = (int *)FUN_00402e14((int *)&PTR_reviewed_launcher_004117c4_0040e794,'\x01',
                                   extraout_ECX_01);
      puStack_30 = &LAB_00438d27;
      uStack_34 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_34;
      puStack_2c = &stack0xfffffffc;
      FUN_004391a8(param_2,(int)piVar5);
      FUN_00438c28(piVar4,piVar5);
      *in_FS_OFFSET = uStack_34;
      puStack_2c = &LAB_00438d2e;
      puStack_30 = (undefined1 *)0x438d26;
      uVar1 = FUN_00402e44(piVar5);
      return uVar1;
    }
  }
  return 0;
}

