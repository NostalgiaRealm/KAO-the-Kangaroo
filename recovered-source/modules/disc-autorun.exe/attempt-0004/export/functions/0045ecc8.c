/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045ecc8 FUN_0045ecc8
 * Signature and identifiers may be inferred. Body: 0045ecc8-0045ee93
 * Decompiler message: 
 */

uint FUN_0045ecc8(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  bool bVar4;
  
  puVar2 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0x18);
  *(undefined4 **)((int)param_1 + 0x1ba) = puVar2;
  *puVar2 = &DAT_0045ecc4;
  iVar1 = param_1[9];
  if (iVar1 == 1) {
    uVar3 = 0;
    if (param_1[8] != 1) {
      *(undefined4 *)(*param_1 + 0x14) = 8;
      uVar3 = (**(code **)*param_1)();
    }
  }
  else {
    uVar3 = iVar1 - 4;
    if (iVar1 - 2U < 2) {
      if (param_1[8] != 3) {
        *(undefined4 *)(*param_1 + 0x14) = 8;
        uVar3 = (**(code **)*param_1)();
      }
    }
    else {
      bVar4 = uVar3 < 2;
      uVar3 = iVar1 - 6;
      if (bVar4) {
        if (param_1[8] != 4) {
          *(undefined4 *)(*param_1 + 0x14) = 8;
          uVar3 = (**(code **)*param_1)();
        }
      }
      else if (param_1[8] < 1) {
        *(undefined4 *)(*param_1 + 0x14) = 8;
        uVar3 = (**(code **)*param_1)();
      }
    }
  }
  iVar1 = param_1[10];
  if (iVar1 == 1) {
    param_1[0x1d] = 1;
    if ((param_1[9] == 1) || (param_1[9] == 3)) {
      puVar2[1] = FUN_0045eb18;
      for (uVar3 = 1; (int)uVar3 < param_1[8]; uVar3 = uVar3 + 1) {
        *(undefined4 *)(param_1[0x35] + 0x30 + uVar3 * 0x54) = 0;
      }
    }
    else {
      *(undefined4 *)(*param_1 + 0x14) = 0x19;
      uVar3 = (**(code **)*param_1)();
    }
  }
  else if (iVar1 == 2) {
    param_1[0x1d] = 3;
    if (param_1[9] == 3) {
      puVar2[1] = FUN_0045e9a0;
      uVar3 = FUN_0045e8e8((int)param_1);
    }
    else if (param_1[9] == 2) {
      puVar2[1] = FUN_0045eaa8;
    }
    else if (param_1[9] == 1) {
      puVar2[1] = FUN_0045eb38;
    }
    else {
      *(undefined4 *)(*param_1 + 0x14) = 0x19;
      uVar3 = (**(code **)*param_1)();
    }
  }
  else if (iVar1 == 4) {
    param_1[0x1d] = 4;
    if (param_1[9] == 5) {
      puVar2[1] = FUN_0045eb84;
      uVar3 = FUN_0045e8e8((int)param_1);
    }
    else if (param_1[9] == 4) {
      puVar2[1] = FUN_0045eaa8;
    }
    else {
      *(undefined4 *)(*param_1 + 0x14) = 0x19;
      uVar3 = (**(code **)*param_1)();
    }
  }
  else if (param_1[10] == param_1[9]) {
    uVar3 = param_1[8];
    param_1[0x1d] = uVar3;
    puVar2[1] = FUN_0045eaa8;
  }
  else {
    *(undefined4 *)(*param_1 + 0x14) = 0x19;
    uVar3 = (**(code **)*param_1)();
  }
  if (param_1[0x14] == 0) {
    param_1[0x1e] = param_1[0x1d];
    return uVar3;
  }
  param_1[0x1e] = 1;
  return uVar3;
}

