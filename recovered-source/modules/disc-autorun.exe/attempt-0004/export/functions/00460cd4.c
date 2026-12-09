/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00460cd4 FUN_00460cd4
 * Signature and identifiers may be inferred. Body: 00460cd4-00460df3
 * Decompiler message: 
 */

void FUN_00460cd4(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  
  puVar2 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0x2c);
  *(undefined4 **)((int)param_1 + 0x1be) = puVar2;
  *puVar2 = FUN_00460bac;
  puVar2[3] = &LAB_00460cc4;
  puVar2[8] = 0;
  puVar2[10] = 0;
  if (param_1[0x1d] != 3) {
    *(undefined4 *)(*param_1 + 0x14) = 0x2e;
    (**(code **)*param_1)();
  }
  uVar3 = (**(code **)param_1[1])(param_1,1,0x80);
  puVar2[6] = uVar3;
  iVar4 = 0;
  do {
    uVar3 = (**(code **)(param_1[1] + 4))(param_1,1,0x1000);
    *(undefined4 *)(puVar2[6] + iVar4 * 4) = uVar3;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x20);
  puVar2[7] = 1;
  if (param_1[0x1a] == 0) {
    puVar2[4] = 0;
  }
  else {
    iVar4 = param_1[0x17];
    if (iVar4 < 8) {
      iVar1 = *param_1;
      *(undefined4 *)(iVar1 + 0x14) = 0x37;
      *(undefined4 *)(iVar1 + 0x18) = 8;
      (**(code **)*param_1)();
    }
    if (0x100 < iVar4) {
      iVar1 = *param_1;
      *(undefined4 *)(iVar1 + 0x14) = 0x38;
      *(undefined4 *)(iVar1 + 0x18) = 0x100;
      (**(code **)*param_1)();
    }
    uVar3 = (**(code **)(param_1[1] + 8))(param_1,1,iVar4,3);
    puVar2[4] = uVar3;
    puVar2[5] = iVar4;
  }
  if (param_1[0x15] != 0) {
    param_1[0x15] = 2;
  }
  if (param_1[0x15] == 2) {
    uVar3 = (**(code **)(param_1[1] + 4))(param_1,1,param_1[0x1b] * 6 + 0xc);
    puVar2[8] = uVar3;
    FUN_00460af4((int)param_1);
  }
  return;
}

