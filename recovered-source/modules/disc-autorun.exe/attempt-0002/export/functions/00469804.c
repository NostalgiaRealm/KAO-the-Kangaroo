/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00469804 FUN_00469804
 * Signature and identifiers may be inferred. Body: 00469804-004698a6;004698bf-00469a4c
 * Decompiler message: 
 */

uint FUN_00469804(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  bool bVar4;
  
  puVar2 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0xc);
  *(undefined4 **)((int)param_1 + 0x155) = puVar2;
  *puVar2 = &DAT_00469800;
  iVar1 = param_1[9];
  if (iVar1 == 1) {
    uVar3 = 0;
    if (param_1[8] != 1) {
      *(undefined4 *)(*param_1 + 0x14) = 7;
      uVar3 = (**(code **)*param_1)();
    }
  }
  else {
    uVar3 = iVar1 - 4;
    if (iVar1 - 2U < 2) {
      if (param_1[8] != 3) {
        *(undefined4 *)(*param_1 + 0x14) = 7;
        uVar3 = (**(code **)*param_1)();
      }
    }
    else {
      bVar4 = uVar3 < 2;
      uVar3 = iVar1 - 6;
      if (bVar4) {
        if (param_1[8] != 4) {
          *(undefined4 *)(*param_1 + 0x14) = 7;
          uVar3 = (**(code **)*param_1)();
        }
      }
      else if (param_1[8] < 1) {
        *(undefined4 *)(*param_1 + 0x14) = 7;
        uVar3 = (**(code **)*param_1)();
      }
    }
  }
  switch(param_1[0xe]) {
  default:
    if ((param_1[0xe] != param_1[9]) || (uVar3 = param_1[0xd], uVar3 != param_1[8])) {
      *(undefined4 *)(*param_1 + 0x14) = 0x19;
      uVar3 = (**(code **)*param_1)();
    }
    puVar2[1] = FUN_0046978c;
    return uVar3;
  case 1:
    break;
  case 2:
    if (param_1[0xd] != 3) {
      *(undefined4 *)(*param_1 + 0x14) = 8;
      uVar3 = (**(code **)*param_1)();
    }
    if (param_1[9] == 2) {
      puVar2[1] = FUN_0046978c;
      return uVar3;
    }
    *(undefined4 *)(*param_1 + 0x14) = 0x19;
    uVar3 = (**(code **)*param_1)();
    return uVar3;
  case 3:
    if (param_1[0xd] != 3) {
      *(undefined4 *)(*param_1 + 0x14) = 8;
      uVar3 = (**(code **)*param_1)();
    }
    if (param_1[9] == 2) {
      *puVar2 = &LAB_004693c8;
      puVar2[1] = FUN_00469468;
      return uVar3;
    }
    if (param_1[9] == 3) {
      puVar2[1] = FUN_0046978c;
      return uVar3;
    }
    *(undefined4 *)(*param_1 + 0x14) = 0x19;
    uVar3 = (**(code **)*param_1)();
    return uVar3;
  case 4:
    if (param_1[0xd] != 4) {
      *(undefined4 *)(*param_1 + 0x14) = 8;
      uVar3 = (**(code **)*param_1)();
    }
    if (param_1[9] == 4) {
      puVar2[1] = FUN_0046978c;
      return uVar3;
    }
    *(undefined4 *)(*param_1 + 0x14) = 0x19;
    uVar3 = (**(code **)*param_1)();
    return uVar3;
  case 5:
    if (param_1[0xd] != 4) {
      *(undefined4 *)(*param_1 + 0x14) = 8;
      uVar3 = (**(code **)*param_1)();
    }
    if (param_1[9] == 4) {
      *puVar2 = &LAB_004693c8;
      puVar2[1] = FUN_004695fc;
      return uVar3;
    }
    if (param_1[9] == 5) {
      puVar2[1] = FUN_0046978c;
      return uVar3;
    }
    *(undefined4 *)(*param_1 + 0x14) = 0x19;
    uVar3 = (**(code **)*param_1)();
    return uVar3;
  }
  if (param_1[0xd] != 1) {
    *(undefined4 *)(*param_1 + 0x14) = 8;
    uVar3 = (**(code **)*param_1)();
  }
  if (param_1[9] == 1) {
    puVar2[1] = FUN_00469740;
    return uVar3;
  }
  if (param_1[9] == 2) {
    *puVar2 = &LAB_004693c8;
    puVar2[1] = FUN_00469570;
    return uVar3;
  }
  if (param_1[9] == 3) {
    puVar2[1] = FUN_00469740;
    return uVar3;
  }
  *(undefined4 *)(*param_1 + 0x14) = 0x19;
  uVar3 = (**(code **)*param_1)();
  return uVar3;
}

