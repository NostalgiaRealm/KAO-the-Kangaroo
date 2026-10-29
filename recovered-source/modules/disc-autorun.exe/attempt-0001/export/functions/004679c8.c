/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004679c8 FUN_004679c8
 * Signature and identifiers may be inferred. Body: 004679c8-00467b8d
 * Decompiler message: 
 */

/* WARNING: Removing unreachable block (ram,0x00467a28) */

void FUN_004679c8(int *param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if ((((param_1[7] == 0) || (param_1[6] == 0)) || (param_1[0xd] < 1)) || (param_1[8] < 1)) {
    *(undefined4 *)(*param_1 + 0x14) = 0x1f;
    (**(code **)*param_1)();
  }
  if ((0xffdc < param_1[7]) || (0xffdc < param_1[6])) {
    iVar3 = *param_1;
    *(undefined4 *)(iVar3 + 0x14) = 0x28;
    *(undefined4 *)(iVar3 + 0x18) = 0xffdc;
    (**(code **)*param_1)();
  }
  if (param_1[0xc] != 8) {
    iVar3 = *param_1;
    *(undefined4 *)(iVar3 + 0x14) = 0xd;
    *(int *)(iVar3 + 0x18) = param_1[0xc];
    (**(code **)*param_1)();
  }
  if (10 < param_1[0xd]) {
    iVar3 = *param_1;
    *(undefined4 *)(iVar3 + 0x14) = 0x18;
    *(int *)(iVar3 + 0x18) = param_1[0xd];
    *(undefined4 *)(iVar3 + 0x1c) = 10;
    (**(code **)*param_1)();
  }
  *(undefined4 *)((int)param_1 + 0xdd) = 1;
  *(undefined4 *)((int)param_1 + 0xe1) = 1;
  iVar3 = param_1[0xf];
  for (iVar4 = 0; iVar4 < param_1[0xd]; iVar4 = iVar4 + 1) {
    if (((*(int *)(iVar3 + 8) < 1) || (4 < *(int *)(iVar3 + 8))) ||
       ((*(int *)(iVar3 + 0xc) < 1 || (4 < *(int *)(iVar3 + 0xc))))) {
      *(undefined4 *)(*param_1 + 0x14) = 0x10;
      (**(code **)*param_1)();
    }
    if (*(int *)(iVar3 + 8) < *(int *)((int)param_1 + 0xdd)) {
      uVar1 = *(undefined4 *)((int)param_1 + 0xdd);
    }
    else {
      uVar1 = *(undefined4 *)(iVar3 + 8);
    }
    *(undefined4 *)((int)param_1 + 0xdd) = uVar1;
    if (*(int *)(iVar3 + 0xc) < *(int *)((int)param_1 + 0xe1)) {
      uVar1 = *(undefined4 *)((int)param_1 + 0xe1);
    }
    else {
      uVar1 = *(undefined4 *)(iVar3 + 0xc);
    }
    *(undefined4 *)((int)param_1 + 0xe1) = uVar1;
    iVar3 = iVar3 + 0x54;
  }
  iVar3 = param_1[0xf];
  for (iVar4 = 0; iVar4 < param_1[0xd]; iVar4 = iVar4 + 1) {
    *(int *)(iVar3 + 4) = iVar4;
    *(undefined4 *)(iVar3 + 0x24) = 8;
    iVar2 = *(int *)((int)param_1 + 0xdd) * 8;
    *(int *)(iVar3 + 0x1c) = (param_1[6] * *(int *)(iVar3 + 8) + iVar2 + -1) / iVar2;
    iVar2 = *(int *)((int)param_1 + 0xe1) * 8;
    *(int *)(iVar3 + 0x20) = (param_1[7] * *(int *)(iVar3 + 0xc) + iVar2 + -1) / iVar2;
    *(int *)(iVar3 + 0x28) =
         (param_1[6] * *(int *)(iVar3 + 8) + *(int *)((int)param_1 + 0xdd) + -1) /
         *(int *)((int)param_1 + 0xdd);
    *(int *)(iVar3 + 0x2c) =
         (param_1[7] * *(int *)(iVar3 + 0xc) + *(int *)((int)param_1 + 0xe1) + -1) /
         *(int *)((int)param_1 + 0xe1);
    *(undefined4 *)(iVar3 + 0x30) = 1;
    iVar3 = iVar3 + 0x54;
  }
  iVar3 = *(int *)((int)param_1 + 0xe1) * 8;
  *(int *)((int)param_1 + 0xe5) = (iVar3 + param_1[7] + -1) / iVar3;
  return;
}

