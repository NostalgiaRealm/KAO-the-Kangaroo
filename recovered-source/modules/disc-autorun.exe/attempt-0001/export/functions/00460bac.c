/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00460bac FUN_00460bac
 * Signature and identifiers may be inferred. Body: 00460bac-00460cc2
 * Decompiler message: 
 */

void FUN_00460bac(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar1 = *(int *)((int)param_1 + 0x1be);
  if (param_1[0x15] != 0) {
    param_1[0x15] = 2;
  }
  if (param_2 == 0) {
    if (param_1[0x15] == 2) {
      *(code **)(iVar1 + 4) = FUN_004607f0;
    }
    else {
      *(code **)(iVar1 + 4) = FUN_00460724;
    }
    *(undefined **)(iVar1 + 8) = &DAT_00460ba8;
    iVar4 = param_1[0x20];
    if (iVar4 < 1) {
      iVar2 = *param_1;
      *(undefined4 *)(iVar2 + 0x14) = 0x37;
      *(undefined4 *)(iVar2 + 0x18) = 1;
      (**(code **)*param_1)();
    }
    if (0x100 < iVar4) {
      iVar4 = *param_1;
      *(undefined4 *)(iVar4 + 0x14) = 0x38;
      *(undefined4 *)(iVar4 + 0x18) = 0x100;
      (**(code **)*param_1)();
    }
    if (param_1[0x15] == 2) {
      if (*(int *)(iVar1 + 0x20) == 0) {
        uVar3 = (**(code **)(param_1[1] + 4))(param_1,1,param_1[0x1b] * 6 + 0xc);
        *(undefined4 *)(iVar1 + 0x20) = uVar3;
      }
      FUN_004592ec();
      if (*(int *)(iVar1 + 0x28) == 0) {
        FUN_00460af4((int)param_1);
      }
      *(undefined4 *)(iVar1 + 0x24) = 0;
    }
  }
  else {
    *(undefined1 **)(iVar1 + 4) = &LAB_0045faec;
    *(undefined1 **)(iVar1 + 8) = &LAB_00460b84;
    *(undefined4 *)(iVar1 + 0x1c) = 1;
  }
  if (*(int *)(iVar1 + 0x1c) != 0) {
    iVar4 = 0;
    do {
      FUN_004592ec();
      iVar4 = iVar4 + 1;
    } while (iVar4 < 0x20);
    *(undefined4 *)(iVar1 + 0x1c) = 0;
  }
  return;
}

