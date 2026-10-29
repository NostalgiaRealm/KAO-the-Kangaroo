/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045bb10 FUN_0045bb10
 * Signature and identifiers may be inferred. Body: 0045bb10-0045bc9a
 * Decompiler message: 
 */

void FUN_0045bb10(int *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int *piStack_10;
  
  if (*(int *)((int)param_1 + 0x13a) == 1) {
    iVar2 = *(int *)((int)param_1 + 0x13e);
    *(undefined4 *)((int)param_1 + 0x14e) = *(undefined4 *)(iVar2 + 0x1c);
    *(undefined4 *)((int)param_1 + 0x152) = *(undefined4 *)(iVar2 + 0x20);
    *(undefined4 *)(iVar2 + 0x34) = 1;
    *(undefined4 *)(iVar2 + 0x38) = 1;
    *(undefined4 *)(iVar2 + 0x3c) = 1;
    *(undefined4 *)(iVar2 + 0x40) = *(undefined4 *)(iVar2 + 0x24);
    *(undefined4 *)(iVar2 + 0x44) = 1;
    uVar3 = *(uint *)(iVar2 + 0x20) % *(uint *)(iVar2 + 0xc);
    if (uVar3 == 0) {
      uVar3 = *(uint *)(iVar2 + 0xc);
    }
    *(uint *)(iVar2 + 0x48) = uVar3;
    *(undefined4 *)((int)param_1 + 0x156) = 1;
    *(undefined4 *)((int)param_1 + 0x15a) = 0;
  }
  else {
    if ((*(int *)((int)param_1 + 0x13a) < 1) || (4 < *(int *)((int)param_1 + 0x13a))) {
      iVar2 = *param_1;
      *(undefined4 *)(iVar2 + 0x14) = 0x18;
      *(undefined4 *)(iVar2 + 0x18) = *(undefined4 *)((int)param_1 + 0x13a);
      *(undefined4 *)(iVar2 + 0x1c) = 4;
      (**(code **)*param_1)();
    }
    iVar2 = *(int *)((int)param_1 + 0x126) * 8;
    *(int *)((int)param_1 + 0x14e) = (iVar2 + param_1[6] + -1) / iVar2;
    iVar2 = *(int *)((int)param_1 + 0x12a) * 8;
    *(int *)((int)param_1 + 0x152) = (iVar2 + param_1[7] + -1) / iVar2;
    *(undefined4 *)((int)param_1 + 0x156) = 0;
    piStack_10 = (int *)((int)param_1 + 0x13e);
    for (iVar2 = 0; iVar2 < *(int *)((int)param_1 + 0x13a); iVar2 = iVar2 + 1) {
      iVar4 = *piStack_10;
      *(undefined4 *)(iVar4 + 0x34) = *(undefined4 *)(iVar4 + 8);
      *(int *)(iVar4 + 0x38) = *(int *)(iVar4 + 0xc);
      *(int *)(iVar4 + 0x3c) = *(int *)(iVar4 + 0x34) * *(int *)(iVar4 + 0xc);
      *(int *)(iVar4 + 0x40) = *(int *)(iVar4 + 0x34) * *(int *)(iVar4 + 0x24);
      uVar3 = *(uint *)(iVar4 + 0x1c) % *(uint *)(iVar4 + 0x34);
      if (uVar3 == 0) {
        uVar3 = *(uint *)(iVar4 + 0x34);
      }
      *(uint *)(iVar4 + 0x44) = uVar3;
      uVar3 = *(uint *)(iVar4 + 0x20) % *(uint *)(iVar4 + 0x38);
      if (uVar3 == 0) {
        uVar3 = *(uint *)(iVar4 + 0x38);
      }
      *(uint *)(iVar4 + 0x48) = uVar3;
      iVar4 = *(int *)(iVar4 + 0x3c);
      if (10 < *(int *)((int)param_1 + 0x156) + iVar4) {
        *(undefined4 *)(*param_1 + 0x14) = 0xb;
        (**(code **)*param_1)();
      }
      while( true ) {
        if (iVar4 < 1) break;
        iVar1 = *(int *)((int)param_1 + 0x156);
        *(int *)((int)param_1 + 0x156) = *(int *)((int)param_1 + 0x156) + 1;
        *(int *)((int)param_1 + iVar1 * 4 + 0x15a) = iVar2;
        iVar4 = iVar4 + -1;
      }
      piStack_10 = piStack_10 + 1;
    }
  }
  return;
}

