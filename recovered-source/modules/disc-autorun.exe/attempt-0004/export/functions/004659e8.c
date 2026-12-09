/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004659e8 FUN_004659e8
 * Signature and identifiers may be inferred. Body: 004659e8-00465a79
 * Decompiler message: 
 */

undefined4 FUN_004659e8(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  byte *pbVar6;
  
  puVar1 = (undefined4 *)param_1[5];
  iVar3 = puVar1[1];
  pbVar5 = (byte *)*puVar1;
  if (iVar3 == 0) {
    iVar3 = (*(code *)puVar1[3])(param_1,param_2,param_3,param_3);
    if (iVar3 == 0) {
      return 0;
    }
    pbVar5 = (byte *)*puVar1;
    iVar3 = puVar1[1];
  }
  iVar3 = iVar3 + -1;
  pbVar6 = pbVar5 + 1;
  iVar4 = (uint)*pbVar5 << 8;
  if (iVar3 == 0) {
    iVar3 = (*(code *)puVar1[3])(param_1);
    if (iVar3 == 0) {
      return 0;
    }
    pbVar6 = (byte *)*puVar1;
    iVar3 = puVar1[1];
  }
  iVar4 = iVar4 + (uint)*pbVar6;
  iVar2 = *param_1;
  *(undefined4 *)(iVar2 + 0x14) = 0x5a;
  *(undefined4 *)(iVar2 + 0x18) = *(undefined4 *)((int)param_1 + 0x192);
  *(int *)(iVar2 + 0x1c) = iVar4;
  (**(code **)(*param_1 + 4))(param_1,1);
  *puVar1 = pbVar6 + 1;
  puVar1[1] = iVar3 + -1;
  (**(code **)(param_1[5] + 0x10))(param_1,iVar4 + -2);
  return 1;
}

