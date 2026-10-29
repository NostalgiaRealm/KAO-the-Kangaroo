/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045b944 FUN_0045b944
 * Signature and identifiers may be inferred. Body: 0045b944-0045bb0d
 * Decompiler message: 
 */

void FUN_0045b944(int *param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if ((0xffdc < param_1[7]) || (0xffdc < param_1[6])) {
    iVar3 = *param_1;
    *(undefined4 *)(iVar3 + 0x14) = 0x28;
    *(undefined4 *)(iVar3 + 0x18) = 0xffdc;
    (**(code **)*param_1)();
  }
  if (param_1[0x34] != 8) {
    iVar3 = *param_1;
    *(undefined4 *)(iVar3 + 0x14) = 0xd;
    *(int *)(iVar3 + 0x18) = param_1[0x34];
    (**(code **)*param_1)();
  }
  if (10 < param_1[8]) {
    iVar3 = *param_1;
    *(undefined4 *)(iVar3 + 0x14) = 0x18;
    *(int *)(iVar3 + 0x18) = param_1[8];
    *(undefined4 *)(iVar3 + 0x1c) = 10;
    (**(code **)*param_1)();
  }
  *(undefined4 *)((int)param_1 + 0x126) = 1;
  *(undefined4 *)((int)param_1 + 0x12a) = 1;
  iVar3 = param_1[0x35];
  for (iVar4 = 0; iVar4 < param_1[8]; iVar4 = iVar4 + 1) {
    if ((((*(int *)(iVar3 + 8) < 1) || (4 < *(int *)(iVar3 + 8))) || (*(int *)(iVar3 + 0xc) < 1)) ||
       (4 < *(int *)(iVar3 + 0xc))) {
      *(undefined4 *)(*param_1 + 0x14) = 0x10;
      (**(code **)*param_1)();
    }
    if (*(int *)(iVar3 + 8) < *(int *)((int)param_1 + 0x126)) {
      uVar1 = *(undefined4 *)((int)param_1 + 0x126);
    }
    else {
      uVar1 = *(undefined4 *)(iVar3 + 8);
    }
    *(undefined4 *)((int)param_1 + 0x126) = uVar1;
    if (*(int *)(iVar3 + 0xc) < *(int *)((int)param_1 + 0x12a)) {
      uVar1 = *(undefined4 *)((int)param_1 + 0x12a);
    }
    else {
      uVar1 = *(undefined4 *)(iVar3 + 0xc);
    }
    *(undefined4 *)((int)param_1 + 0x12a) = uVar1;
    iVar3 = iVar3 + 0x54;
  }
  *(undefined4 *)((int)param_1 + 0x12e) = 8;
  iVar3 = param_1[0x35];
  for (iVar4 = 0; iVar4 < param_1[8]; iVar4 = iVar4 + 1) {
    *(undefined4 *)(iVar3 + 0x24) = 8;
    iVar2 = *(int *)((int)param_1 + 0x126) * 8;
    *(int *)(iVar3 + 0x1c) = (param_1[6] * *(int *)(iVar3 + 8) + iVar2 + -1) / iVar2;
    iVar2 = *(int *)((int)param_1 + 0x12a) * 8;
    *(int *)(iVar3 + 0x20) = (param_1[7] * *(int *)(iVar3 + 0xc) + iVar2 + -1) / iVar2;
    *(int *)(iVar3 + 0x28) =
         (param_1[6] * *(int *)(iVar3 + 8) + *(int *)((int)param_1 + 0x126) + -1) /
         *(int *)((int)param_1 + 0x126);
    *(int *)(iVar3 + 0x2c) =
         (param_1[7] * *(int *)(iVar3 + 0xc) + *(int *)((int)param_1 + 0x12a) + -1) /
         *(int *)((int)param_1 + 0x12a);
    *(undefined4 *)(iVar3 + 0x30) = 1;
    *(undefined4 *)(iVar3 + 0x4c) = 0;
    iVar3 = iVar3 + 0x54;
  }
  iVar3 = *(int *)((int)param_1 + 0x12a) * 8;
  *(int *)((int)param_1 + 0x132) = (iVar3 + param_1[7] + -1) / iVar3;
  if ((*(int *)((int)param_1 + 0x13a) < param_1[8]) || (param_1[0x36] != 0)) {
    *(undefined4 *)(*(int *)((int)param_1 + 0x1a6) + 0x10) = 1;
  }
  else {
    *(undefined4 *)(*(int *)((int)param_1 + 0x1a6) + 0x10) = 0;
  }
  return;
}

