/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045c3fc FUN_0045c3fc
 * Signature and identifiers may be inferred. Body: 0045c3fc-0045c5eb
 * Decompiler message: 
 */

void FUN_0045c3fc(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_1[4] != 0xca) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  if ((uint)param_1[0xc] < (uint)(param_1[0xb] << 3)) {
    if ((uint)param_1[0xc] < (uint)(param_1[0xb] << 2)) {
      if ((uint)param_1[0xc] < (uint)(param_1[0xb] * 2)) {
        param_1[0x1b] = param_1[6];
        param_1[0x1c] = param_1[7];
        *(undefined4 *)((int)param_1 + 0x12e) = 8;
      }
      else {
        iVar1 = (int)(param_1[6] + 1U) >> 1;
        if (iVar1 < 0) {
          iVar1 = iVar1 + (uint)((param_1[6] + 1U & 1) != 0);
        }
        param_1[0x1b] = iVar1;
        iVar1 = (int)(param_1[7] + 1U) >> 1;
        if (iVar1 < 0) {
          iVar1 = iVar1 + (uint)((param_1[7] + 1U & 1) != 0);
        }
        param_1[0x1c] = iVar1;
        *(undefined4 *)((int)param_1 + 0x12e) = 4;
      }
    }
    else {
      iVar1 = param_1[6] + 3;
      if (iVar1 < 0) {
        iVar1 = param_1[6] + 6;
      }
      param_1[0x1b] = iVar1 >> 2;
      iVar1 = param_1[7] + 3;
      if (iVar1 < 0) {
        iVar1 = param_1[7] + 6;
      }
      param_1[0x1c] = iVar1 >> 2;
      *(undefined4 *)((int)param_1 + 0x12e) = 2;
    }
  }
  else {
    iVar1 = param_1[6] + 7;
    if (iVar1 < 0) {
      iVar1 = param_1[6] + 0xe;
    }
    param_1[0x1b] = iVar1 >> 3;
    iVar1 = param_1[7] + 7;
    if (iVar1 < 0) {
      iVar1 = param_1[7] + 0xe;
    }
    param_1[0x1c] = iVar1 >> 3;
    *(undefined4 *)((int)param_1 + 0x12e) = 1;
  }
  iVar1 = param_1[0x35];
  for (iVar2 = 0; iVar2 < param_1[8]; iVar2 = iVar2 + 1) {
    for (iVar3 = *(int *)((int)param_1 + 0x12e);
        ((iVar3 < 8 &&
         (*(int *)(iVar1 + 8) * iVar3 * 2 <=
          *(int *)((int)param_1 + 0x126) * *(int *)((int)param_1 + 0x12e))) &&
        (*(int *)(iVar1 + 0xc) * iVar3 * 2 <=
         *(int *)((int)param_1 + 0x12a) * *(int *)((int)param_1 + 0x12e))); iVar3 = iVar3 * 2) {
    }
    *(int *)(iVar1 + 0x24) = iVar3;
    iVar1 = iVar1 + 0x54;
  }
  iVar1 = param_1[0x35];
  for (iVar2 = 0; iVar2 < param_1[8]; iVar2 = iVar2 + 1) {
    iVar3 = *(int *)((int)param_1 + 0x126) * 8;
    *(int *)(iVar1 + 0x28) =
         (*(int *)(iVar1 + 8) * *(int *)(iVar1 + 0x24) * param_1[6] + iVar3 + -1) / iVar3;
    iVar3 = *(int *)((int)param_1 + 0x12a) * 8;
    *(int *)(iVar1 + 0x2c) =
         (*(int *)(iVar1 + 0xc) * *(int *)(iVar1 + 0x24) * param_1[7] + iVar3 + -1) / iVar3;
    iVar1 = iVar1 + 0x54;
  }
  iVar1 = param_1[10];
  if (iVar1 == 1) {
    param_1[0x1d] = 1;
  }
  else if (iVar1 - 2U < 2) {
    param_1[0x1d] = 3;
  }
  else if (iVar1 - 4U < 2) {
    param_1[0x1d] = 4;
  }
  else {
    param_1[0x1d] = param_1[8];
  }
  if (param_1[0x14] == 0) {
    iVar1 = param_1[0x1d];
  }
  else {
    iVar1 = 1;
  }
  param_1[0x1e] = iVar1;
  iVar1 = FUN_0045c36c((int)param_1);
  if (iVar1 == 0) {
    param_1[0x1f] = 1;
  }
  else {
    param_1[0x1f] = *(int *)((int)param_1 + 0x12a);
  }
  return;
}

