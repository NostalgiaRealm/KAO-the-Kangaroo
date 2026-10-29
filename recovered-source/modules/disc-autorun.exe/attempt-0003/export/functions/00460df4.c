/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00460df4 FUN_00460df4
 * Signature and identifiers may be inferred. Body: 00460df4-00460eba
 * Decompiler message: 
 */

void FUN_00460df4(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uStack_10;
  
  iVar1 = *(int *)(param_1 + 0x19a);
  iVar2 = *(int *)(param_1 + 0x12e);
  iVar3 = (*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,*(int *)(param_1 + 0x20) << 3);
  *(int *)(iVar1 + 0x38) = iVar3;
  *(int *)(iVar1 + 0x3c) = iVar3 + *(int *)(param_1 + 0x20) * 4;
  uStack_10 = *(int *)(param_1 + 0xd4);
  for (iVar3 = 0; iVar3 < *(int *)(param_1 + 0x20); iVar3 = iVar3 + 1) {
    iVar4 = (*(int *)(uStack_10 + 0xc) * *(int *)(uStack_10 + 0x24)) / *(int *)(param_1 + 0x12e);
    iVar5 = (*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,(iVar2 + 4) * iVar4 * 8);
    iVar5 = iVar5 + iVar4 * 4;
    *(int *)(*(int *)(iVar1 + 0x38) + iVar3 * 4) = iVar5;
    *(int *)(*(int *)(iVar1 + 0x3c) + iVar3 * 4) = iVar5 + (iVar2 + 4) * iVar4 * 4;
    uStack_10 = uStack_10 + 0x54;
  }
  return;
}

