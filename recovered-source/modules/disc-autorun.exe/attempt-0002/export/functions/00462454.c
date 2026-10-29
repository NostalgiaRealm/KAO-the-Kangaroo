/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00462454 FUN_00462454
 * Signature and identifiers may be inferred. Body: 00462454-00462564
 * Decompiler message: 
 */

void FUN_00462454(int param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  int iVar6;
  int iStack_1c;
  int iStack_18;
  undefined4 *puStack_14;
  
  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x74);
  *(undefined4 **)(param_1 + 0x19e) = puVar1;
  *puVar1 = &LAB_00461518;
  puVar1[2] = FUN_00461528;
  puVar1[0x1c] = 0;
  if (param_2 == 0) {
    iVar2 = (**(code **)(*(int *)(param_1 + 4) + 4))(param_1,1,0x500);
    piVar5 = puVar1 + 8;
    iVar6 = 0;
    do {
      iVar3 = iVar6 + 1;
      *piVar5 = iVar6 * 0x80 + iVar2;
      piVar5 = piVar5 + 1;
      iVar6 = iVar3;
    } while (iVar3 < 10);
    puVar1[1] = &LAB_004617b4;
    puVar1[3] = FUN_00461564;
    puVar1[4] = 0;
  }
  else {
    iStack_1c = 0;
    iVar6 = *(int *)(param_1 + 0xd4);
    puStack_14 = puVar1 + 0x12;
    for (; iStack_1c < *(int *)(param_1 + 0x20); iStack_1c = iStack_1c + 1) {
      iStack_18 = *(int *)(iVar6 + 0xc);
      if (*(int *)(param_1 + 0xd8) != 0) {
        iStack_18 = iStack_18 * 3;
      }
      iVar2 = FUN_0046614c(*(int *)(iVar6 + 0x1c),*(int *)(iVar6 + 8));
      iVar3 = FUN_0046614c(*(int *)(iVar6 + 0x20),*(int *)(iVar6 + 0xc));
      uVar4 = (**(code **)(*(int *)(param_1 + 4) + 0x14))(param_1,1,1,iStack_18,iVar3,iVar2);
      *puStack_14 = uVar4;
      puStack_14 = puStack_14 + 1;
      iVar6 = iVar6 + 0x54;
    }
    puVar1[1] = FUN_004617b8;
    puVar1[3] = FUN_004619a8;
    puVar1[4] = puVar1 + 0x12;
  }
  return;
}

