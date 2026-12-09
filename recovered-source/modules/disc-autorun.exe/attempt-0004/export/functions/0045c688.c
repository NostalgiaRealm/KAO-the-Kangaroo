/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045c688 FUN_0045c688
 * Signature and identifiers may be inferred. Body: 0045c688-0045c895
 * Decompiler message: 
 */

/* WARNING: Removing unreachable block (ram,0x0045c6ac) */

void FUN_0045c688(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 extraout_ECX;
  undefined4 uVar5;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  iVar1 = *(int *)((int)param_1 + 0x196);
  FUN_0045c3fc(param_1);
  FUN_0045c5ec((int)param_1);
  *(undefined4 *)(iVar1 + 0xc) = 0;
  uVar3 = FUN_0045c36c((int)param_1);
  *(undefined4 *)(iVar1 + 0x10) = uVar3;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(undefined4 *)(iVar1 + 0x18) = 0;
  if ((param_1[0x14] == 0) || (param_1[0xf] == 0)) {
    param_1[0x18] = 0;
    param_1[0x19] = 0;
    param_1[0x1a] = 0;
  }
  uVar3 = 0;
  uVar5 = 0;
  if (param_1[0x14] != 0) {
    if (param_1[0x10] != 0) {
      *(undefined4 *)(*param_1 + 0x14) = 0x2e;
      (**(code **)*param_1)();
      uVar5 = extraout_ECX;
      uVar3 = extraout_EDX;
    }
    if (param_1[0x1d] == 3) {
      if (param_1[0x21] == 0) {
        if (param_1[0x16] == 0) {
          param_1[0x18] = 1;
        }
        else {
          param_1[0x1a] = 1;
        }
      }
      else {
        param_1[0x19] = 1;
      }
    }
    else {
      param_1[0x18] = 1;
      uVar5 = 0;
      param_1[0x19] = 0;
      param_1[0x1a] = 0;
      uVar3 = 0;
      param_1[0x21] = 0;
    }
    if (param_1[0x18] != 0) {
      FUN_0045fa58(param_1);
      uVar3 = *(undefined4 *)((int)param_1 + 0x1be);
      *(undefined4 *)(iVar1 + 0x14) = uVar3;
      uVar5 = extraout_ECX_00;
    }
    if ((param_1[0x1a] != 0) || (param_1[0x19] != 0)) {
      FUN_00460cd4(param_1);
      uVar3 = *(undefined4 *)((int)param_1 + 0x1be);
      *(undefined4 *)(iVar1 + 0x18) = uVar3;
      uVar5 = extraout_ECX_01;
    }
  }
  if (param_1[0x10] == 0) {
    if (*(int *)(iVar1 + 0x10) == 0) {
      FUN_0045ecc8(param_1);
      FUN_0046302c(param_1);
    }
    else {
      FUN_0045e868((int)param_1);
    }
    FUN_004627c8((int)param_1,param_1[0x1a]);
    uVar5 = extraout_ECX_02;
    uVar3 = extraout_EDX_00;
  }
  FUN_00462acc((int)param_1,uVar3,uVar5);
  if (param_1[0x37] == 0) {
    if (param_1[0x36] == 0) {
      FUN_0045e2bc((int)param_1);
    }
    else {
      FUN_0045d7f8((int)param_1);
    }
  }
  else {
    *(undefined4 *)(*param_1 + 0x14) = 1;
    (**(code **)*param_1)();
  }
  if ((*(int *)(*(int *)((int)param_1 + 0x1a6) + 0x10) == 0) && (param_1[0xf] == 0)) {
    iVar4 = 0;
  }
  else {
    iVar4 = 1;
  }
  FUN_00462454((int)param_1,iVar4);
  if (param_1[0x10] == 0) {
    FUN_004613ec(param_1,0);
  }
  (**(code **)(param_1[1] + 0x18))();
  (**(code **)(*(int *)((int)param_1 + 0x1a6) + 8))();
  if (((param_1[2] != 0) && (param_1[0xf] == 0)) &&
     (*(int *)(*(int *)((int)param_1 + 0x1a6) + 0x10) != 0)) {
    if (param_1[0x36] == 0) {
      iVar4 = param_1[8];
    }
    else {
      iVar4 = param_1[8] * 3 + 2;
    }
    iVar2 = param_1[2];
    *(undefined4 *)(iVar2 + 4) = 0;
    *(int *)(iVar2 + 8) = *(int *)((int)param_1 + 0x132) * iVar4;
    *(undefined4 *)(iVar2 + 0xc) = 0;
    uVar3 = 3;
    if (param_1[0x1a] == 0) {
      uVar3 = 2;
    }
    *(undefined4 *)(param_1[2] + 0x10) = uVar3;
    *(int *)(iVar1 + 0xc) = *(int *)(iVar1 + 0xc) + 1;
  }
  return;
}

