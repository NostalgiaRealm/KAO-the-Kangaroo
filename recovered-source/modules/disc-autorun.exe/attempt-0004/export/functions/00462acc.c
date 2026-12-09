/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00462acc FUN_00462acc
 * Signature and identifiers may be inferred. Body: 00462acc-00462b44
 * Decompiler message: 
 */

void FUN_00462acc(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x54,param_3);
  *(undefined4 **)(param_1 + 0x1b2) = puVar1;
  *puVar1 = &LAB_0046285c;
  puVar1 = puVar1 + 0xb;
  iVar3 = *(int *)(param_1 + 0xd4);
  for (iVar4 = 0; iVar4 < *(int *)(param_1 + 0x20); iVar4 = iVar4 + 1) {
    uVar2 = (*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x100);
    *(undefined4 *)(iVar3 + 0x50) = uVar2;
    FUN_004592ec();
    *puVar1 = 0xffffffff;
    puVar1 = puVar1 + 1;
    iVar3 = iVar3 + 0x54;
  }
  return;
}

