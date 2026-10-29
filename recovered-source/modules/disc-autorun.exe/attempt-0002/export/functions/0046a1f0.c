/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046a1f0 FUN_0046a1f0
 * Signature and identifiers may be inferred. Body: 0046a1f0-0046a374
 * Decompiler message: 
 */

undefined4 * FUN_0046a1f0(int *param_1)

{
  bool bVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  
  bVar1 = true;
  puVar2 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0x34);
  *(undefined4 **)((int)param_1 + 0x159) = puVar2;
  *puVar2 = &DAT_00469a50;
  puVar2[1] = FUN_00469aa4;
  puVar2[2] = 0;
  if (param_1[0x2d] != 0) {
    *(undefined4 *)(*param_1 + 0x14) = 0x17;
    (**(code **)*param_1)();
  }
  iVar5 = param_1[0xf];
  puVar6 = puVar2 + 3;
  puVar3 = puVar2;
  for (iVar4 = 0; iVar4 < param_1[0xd]; iVar4 = iVar4 + 1) {
    puVar3 = *(undefined4 **)(iVar5 + 8);
    if ((puVar3 == *(undefined4 **)((int)param_1 + 0xdd)) &&
       (*(int *)(iVar5 + 0xc) == *(int *)((int)param_1 + 0xe1))) {
      if (param_1[0x2e] == 0) {
        *puVar6 = FUN_00469c38;
      }
      else {
        *puVar6 = FUN_0046a060;
        puVar2[2] = 1;
      }
    }
    else {
      puVar3 = (undefined4 *)(*(int *)(iVar5 + 8) * 2);
      if ((puVar3 == *(undefined4 **)((int)param_1 + 0xdd)) &&
         (*(int *)(iVar5 + 0xc) == *(int *)((int)param_1 + 0xe1))) {
        bVar1 = false;
        *puVar6 = FUN_00469c84;
      }
      else {
        puVar3 = (undefined4 *)(*(int *)(iVar5 + 8) * 2);
        if ((puVar3 == *(undefined4 **)((int)param_1 + 0xdd)) &&
           (*(int *)(iVar5 + 0xc) * 2 == *(int *)((int)param_1 + 0xe1))) {
          if (param_1[0x2e] == 0) {
            *puVar6 = FUN_00469d18;
          }
          else {
            *puVar6 = FUN_00469dd0;
            puVar2[2] = 1;
          }
        }
        else if ((*(int *)((int)param_1 + 0xdd) % *(int *)(iVar5 + 8) == 0) &&
                (puVar3 = (undefined4 *)(*(int *)((int)param_1 + 0xe1) / *(int *)(iVar5 + 0xc)),
                *(int *)((int)param_1 + 0xe1) % *(int *)(iVar5 + 0xc) == 0)) {
          bVar1 = false;
          *puVar6 = FUN_00469b28;
        }
        else {
          *(undefined4 *)(*param_1 + 0x14) = 0x25;
          puVar3 = (undefined4 *)(**(code **)*param_1)();
        }
      }
    }
    puVar6 = puVar6 + 1;
    iVar5 = iVar5 + 0x54;
  }
  if ((param_1[0x2e] != 0) && (!bVar1)) {
    *(undefined4 *)(*param_1 + 0x14) = 0x62;
    puVar3 = (undefined4 *)(**(code **)(*param_1 + 4))(param_1,0);
  }
  return puVar3;
}

