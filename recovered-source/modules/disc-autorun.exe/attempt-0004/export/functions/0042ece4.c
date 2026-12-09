/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042ece4 FUN_0042ece4
 * Signature and identifiers may be inferred. Body: 0042ece4-0042eda9;0042edb1-0042edcd
 * Decompiler message: 
 */

void FUN_0042ece4(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puVar4 = &stack0xfffffffc;
  puVar5 = &stack0xfffffffc;
  puVar6 = &stack0xfffffffc;
  puVar7 = &stack0xfffffffc;
  puVar8 = &stack0xfffffffc;
  if ((((char)param_1[0x51] != '\0') && ((char)param_1[0x5f] != '\0')) && (param_1[0x52] != 0)) {
    puStack_1c = (undefined1 *)0x42ed28;
    (**(code **)(*(int *)param_1[0x52] + 0x2c))((int *)param_1[0x52],0);
  }
  puStack_20 = (undefined1 *)0x42ed2e;
  puStack_1c = &stack0xfffffffc;
  uVar2 = FUN_0042ec90();
  puVar1 = puStack_1c;
  if ((char)uVar2 != '\0') {
    puStack_1c = (undefined1 *)0x42ed41;
    (**(code **)(*param_1 + 0x84))(param_1,param_3);
    puStack_1c = (undefined1 *)0x42ed4d;
    piVar3 = (int *)FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',extraout_ECX
                                );
    puStack_20 = &LAB_0042edaa;
    uStack_24 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_24;
    puStack_1c = &stack0xfffffffc;
    FUN_0042eb3c(1,extraout_EDX_00,extraout_ECX_00,(int)&stack0xfffffffc);
    FUN_0042eb3c(2,extraout_EDX_01,puVar4,(int)&stack0xfffffffc);
    FUN_0042eb3c(3,extraout_EDX_02,puVar5,(int)&stack0xfffffffc);
    FUN_0042eb3c(4,extraout_EDX_03,puVar6,(int)&stack0xfffffffc);
    FUN_0042eb3c(5,extraout_EDX_04,puVar7,(int)&stack0xfffffffc);
    FUN_0042eb3c(0,extraout_EDX_05,puVar8,(int)&stack0xfffffffc);
    *in_FS_OFFSET = uStack_24;
    puStack_1c = (undefined1 *)0x42edb1;
    puStack_20 = (undefined1 *)0x42eda9;
    FUN_00402e44(piVar3);
    return;
  }
  if ((char)param_1[0x5a] != '\0') {
    puStack_1c = (undefined1 *)0x42edc9;
    FUN_00403020(param_1,extraout_EDX,puVar1);
  }
  return;
}

