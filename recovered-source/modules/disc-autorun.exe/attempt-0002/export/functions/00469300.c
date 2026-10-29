/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00469300 FUN_00469300
 * Signature and identifiers may be inferred. Body: 00469300-004693c4
 * Decompiler message: 
 */

void FUN_00469300(int param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  int iVar6;
  int iStack_14;
  
  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x68);
  *(undefined4 **)(param_1 + 0x14d) = puVar1;
  *puVar1 = FUN_00468be4;
  if (param_2 == 0) {
    iVar2 = (**(code **)(*(int *)(param_1 + 4) + 4))(param_1,1,0x500);
    piVar5 = puVar1 + 6;
    iVar6 = 0;
    do {
      iVar3 = iVar6 + 1;
      *piVar5 = iVar6 * 0x80 + iVar2;
      piVar5 = piVar5 + 1;
      iVar6 = iVar3;
    } while (iVar3 < 10);
    puVar1[0x10] = 0;
  }
  else {
    iStack_14 = 0;
    iVar6 = *(int *)(param_1 + 0x3c);
    puVar1 = puVar1 + 0x10;
    for (; iStack_14 < *(int *)(param_1 + 0x34); iStack_14 = iStack_14 + 1) {
      iVar2 = FUN_0046614c(*(int *)(iVar6 + 0x1c),*(int *)(iVar6 + 8));
      iVar3 = FUN_0046614c(*(int *)(iVar6 + 0x20),*(int *)(iVar6 + 0xc));
      uVar4 = (**(code **)(*(int *)(param_1 + 4) + 0x14))
                        (param_1,1,0,*(undefined4 *)(iVar6 + 0xc),iVar3,iVar2);
      *puVar1 = uVar4;
      puVar1 = puVar1 + 1;
      iVar6 = iVar6 + 0x54;
    }
  }
  return;
}

