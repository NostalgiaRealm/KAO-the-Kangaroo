/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046c420 FUN_0046c420
 * Signature and identifiers may be inferred. Body: 0046c420-0046c490
 * Decompiler message: 
 */

void FUN_0046c420(int *param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  byte bVar6;
  int local_30;
  int local_2c;
  undefined4 local_28 [6];
  int *local_10;
  
  bVar6 = 0;
  iVar1 = *(int *)((int)param_1 + 0x161);
  local_30 = *(int *)param_1[5];
  local_2c = ((int *)param_1[5])[1];
  puVar4 = (undefined4 *)(iVar1 + 0xc);
  puVar5 = local_28;
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  local_10 = param_1;
  iVar3 = FUN_0046c100(&local_30);
  if (iVar3 == 0) {
    *(undefined4 *)(*param_1 + 0x14) = 0x16;
    (**(code **)*param_1)();
  }
  piVar2 = (int *)param_1[5];
  *piVar2 = local_30;
  piVar2[1] = local_2c;
  puVar4 = local_28;
  puVar5 = (undefined4 *)(iVar1 + 0xc);
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + (uint)bVar6 * -2 + 1;
    puVar5 = puVar5 + (uint)bVar6 * -2 + 1;
  }
  return;
}

