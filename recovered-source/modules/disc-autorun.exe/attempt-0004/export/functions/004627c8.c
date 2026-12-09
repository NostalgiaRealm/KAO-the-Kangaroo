/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004627c8 FUN_004627c8
 * Signature and identifiers may be inferred. Body: 004627c8-00462858
 * Decompiler message: 
 */

void FUN_004627c8(int param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x1c);
  *(undefined4 **)(param_1 + 0x1a2) = puVar1;
  *puVar1 = &LAB_00462568;
  puVar1[2] = 0;
  puVar1[3] = 0;
  if (*(int *)(param_1 + 0x50) != 0) {
    iVar3 = *(int *)(param_1 + 0x12a);
    puVar1[4] = iVar3;
    if (param_2 == 0) {
      uVar4 = (**(code **)(*(int *)(param_1 + 4) + 8))
                        (param_1,1,*(int *)(param_1 + 0x6c) * *(int *)(param_1 + 0x74),puVar1[4]);
      puVar1[3] = uVar4;
    }
    else {
      iVar2 = *(int *)(param_1 + 0x6c) * *(int *)(param_1 + 0x74);
      iVar3 = FUN_0046614c(*(int *)(param_1 + 0x70),iVar3);
      uVar4 = (**(code **)(*(int *)(param_1 + 4) + 0x10))(param_1,1,0,puVar1[4],iVar3,iVar2);
      puVar1[2] = uVar4;
    }
  }
  return;
}

