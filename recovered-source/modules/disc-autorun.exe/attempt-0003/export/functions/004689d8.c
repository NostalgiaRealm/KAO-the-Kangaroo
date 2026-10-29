/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004689d8 FUN_004689d8
 * Signature and identifiers may be inferred. Body: 004689d8-00468aee
 * Decompiler message: 
 */

void FUN_004689d8(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  int iStack_20;
  int iStack_1c;
  undefined4 *puStack_18;
  undefined4 *puStack_14;
  
  iVar5 = *(int *)(param_1 + 0x149);
  iVar2 = *(int *)(param_1 + 0xe1);
  puStack_18 = (undefined4 *)
               (*(code *)**(undefined4 **)(param_1 + 4))
                         (param_1,1,*(int *)(param_1 + 0x34) * iVar2 * 0x14);
  iStack_20 = 0;
  iStack_1c = *(int *)(param_1 + 0x3c);
  puStack_14 = (undefined4 *)(iVar5 + 8);
  for (; iStack_20 < *(int *)(param_1 + 0x34); iStack_20 = iStack_20 + 1) {
    puVar4 = (undefined4 *)
             (**(code **)(*(int *)(param_1 + 4) + 8))
                       (param_1,1,
                        (*(int *)(iStack_1c + 0x1c) * 8 * *(int *)(param_1 + 0xdd)) /
                        *(int *)(iStack_1c + 8),iVar2 * 3);
    FUN_00459304();
    iVar5 = 0;
    puVar6 = puVar4;
    puVar7 = puStack_18;
    if (0 < iVar2) {
      do {
        *puVar7 = puVar4[iVar5 + iVar2 * 2];
        iVar1 = iVar5 + iVar2 * 4;
        iVar5 = iVar5 + 1;
        puVar7 = puVar7 + 1;
        uVar3 = *puVar6;
        puVar6 = puVar6 + 1;
        puStack_18[iVar1] = uVar3;
      } while (iVar5 < iVar2);
    }
    *puStack_14 = puStack_18 + iVar2;
    puStack_18 = puStack_18 + iVar2 * 5;
    puStack_14 = puStack_14 + 1;
    iStack_1c = iStack_1c + 0x54;
  }
  return;
}

