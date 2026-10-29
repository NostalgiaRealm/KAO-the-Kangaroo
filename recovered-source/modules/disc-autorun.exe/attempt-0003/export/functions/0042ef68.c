/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042ef68 FUN_0042ef68
 * Signature and identifiers may be inferred. Body: 0042ef68-0042f04e;0042f0a0-0042f0a6
 * Decompiler message: 
 */

void FUN_0042ef68(int *param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 uVar5;
  undefined4 extraout_ECX_03;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar6;
  undefined4 extraout_EDX_02;
  undefined3 uVar7;
  int iVar8;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puStack_20 = (undefined1 *)0x42ef7f;
  iVar1 = FUN_0042f2fc((int)param_1);
  if (iVar1 != 0) {
    puStack_20 = (undefined1 *)0x42ef93;
    piVar2 = (int *)FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',extraout_ECX
                                );
    puStack_20 = (undefined1 *)0x42ef9e;
    FUN_0042ee64((int)param_1);
    puStack_24 = &LAB_0042f04f;
    uStack_28 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_28;
    puStack_20 = &stack0xfffffffc;
    iVar1 = FUN_0042f2fc((int)param_1);
    uVar5 = extraout_ECX_00;
    uVar6 = extraout_EDX;
    if (-1 < iVar1 + -1) {
      iVar8 = 0;
      do {
        iVar3 = FUN_0042f2c0((int)param_1,iVar8);
        uVar5 = extraout_ECX_01;
        uVar6 = extraout_EDX_00;
        if ((byte)(*(char *)(iVar3 + 0x4b) - 3U) < 2) {
          iVar3 = FUN_0042f2c0((int)param_1,iVar8);
          FUN_0040f704(piVar2,iVar3);
          uVar5 = extraout_ECX_02;
          uVar6 = extraout_EDX_01;
        }
        iVar8 = iVar8 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    FUN_00403020(param_1,uVar6,uVar5);
    *in_FS_OFFSET = uStack_28;
    puStack_20 = &DAT_0042f056;
    while (0 < piVar2[2]) {
      puStack_24 = (undefined1 *)0x42f00f;
      piVar4 = (int *)FUN_0040f860(piVar2,piVar2[2] + -1);
      uVar7 = (undefined3)((uint)extraout_EDX_02 >> 8);
      if (*(char *)((int)piVar4 + 0x4b) == '\x03') {
        puStack_24 = (undefined1 *)0x42f01c;
        FUN_0042b8d4(piVar4,CONCAT31(uVar7,4),extraout_ECX_03);
      }
      else {
        puStack_24 = (undefined1 *)0x42f025;
        FUN_0042b8d4(piVar4,CONCAT31(uVar7,3),extraout_ECX_03);
      }
      puStack_24 = (undefined1 *)0x42f034;
      FUN_0040f750(piVar2,piVar2[2] + -1);
    }
    puStack_24 = (undefined1 *)0x42f046;
    FUN_00402e44(piVar2);
    puStack_24 = (undefined1 *)0x42f04e;
    FUN_0042ee6c(param_1);
    return;
  }
  return;
}

