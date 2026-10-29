/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042ee94 FUN_0042ee94
 * Signature and identifiers may be inferred. Body: 0042ee94-0042ef58
 * Decompiler message: 
 */

void FUN_0042ee94(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar7;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puStack_20 = (undefined1 *)0x42eeac;
  piVar1 = (int *)FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',param_3);
  puStack_24 = &LAB_0042ef59;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = &stack0xfffffffc;
  iVar2 = FUN_0042bd20(param_1);
  iVar3 = FUN_0042f2fc((int)param_1);
  if (-1 < iVar3 + -1) {
    iVar6 = 0;
    do {
      piVar4 = (int *)FUN_0042f2c0((int)param_1,iVar6);
      if (piVar4[1] == param_1[1]) {
        iVar5 = FUN_0042f2c0((int)param_1,iVar6);
        FUN_0040f704(piVar1,iVar5);
        FUN_0042badc(piVar4,(iVar2 - piVar4[0xe]) - piVar4[0xc]);
      }
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  iVar2 = piVar1[2];
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      uVar7 = 0;
      iVar6 = FUN_0040f860(piVar1,iVar3);
      FUN_0042d260(iVar6,0xb03e,0,uVar7);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0042ef60;
  puStack_24 = (undefined1 *)0x42ef58;
  FUN_00402e44(piVar1);
  return;
}

