/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00465b90 FUN_00465b90
 * Signature and identifiers may be inferred. Body: 00465b90-00465c2a
 * Decompiler message: 
 */

undefined4 FUN_00465b90(int *param_1)

{
  byte bVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  byte *pbVar6;
  
  puVar2 = (undefined4 *)param_1[5];
  pbVar6 = (byte *)*puVar2;
  iVar4 = puVar2[1];
  if (iVar4 == 0) {
    iVar4 = (*(code *)puVar2[3])(param_1);
    if (iVar4 == 0) {
      return 0;
    }
    pbVar6 = (byte *)*puVar2;
    iVar4 = puVar2[1];
  }
  iVar4 = iVar4 + -1;
  bVar1 = *pbVar6;
  pbVar6 = pbVar6 + 1;
  if (iVar4 == 0) {
    iVar4 = (*(code *)puVar2[3])(param_1);
    if (iVar4 == 0) {
      return 0;
    }
    pbVar6 = (byte *)*puVar2;
    iVar4 = puVar2[1];
  }
  uVar5 = (uint)*pbVar6;
  if ((bVar1 != 0xff) || (uVar5 != 0xd8)) {
    iVar3 = *param_1;
    *(undefined4 *)(iVar3 + 0x14) = 0x34;
    *(uint *)(iVar3 + 0x18) = (uint)bVar1;
    *(uint *)(iVar3 + 0x1c) = uVar5;
    (**(code **)*param_1)();
  }
  *(uint *)((int)param_1 + 0x192) = uVar5;
  *puVar2 = pbVar6 + 1;
  puVar2[1] = iVar4 + -1;
  return 1;
}

