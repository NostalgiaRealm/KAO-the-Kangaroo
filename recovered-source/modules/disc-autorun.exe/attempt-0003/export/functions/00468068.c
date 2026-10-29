/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00468068 FUN_00468068
 * Signature and identifiers may be inferred. Body: 00468068-00468215
 * Decompiler message: 
 */

void FUN_00468068(int *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int *piStack_10;
  
  if (*(int *)((int)param_1 + 0xe9) == 1) {
    iVar2 = *(int *)((int)param_1 + 0xed);
    *(undefined4 *)((int)param_1 + 0xfd) = *(undefined4 *)(iVar2 + 0x1c);
    *(undefined4 *)((int)param_1 + 0x101) = *(undefined4 *)(iVar2 + 0x20);
    *(undefined4 *)(iVar2 + 0x34) = 1;
    *(undefined4 *)(iVar2 + 0x38) = 1;
    *(undefined4 *)(iVar2 + 0x3c) = 1;
    *(undefined4 *)(iVar2 + 0x40) = 8;
    *(undefined4 *)(iVar2 + 0x44) = 1;
    uVar3 = *(uint *)(iVar2 + 0x20) % *(uint *)(iVar2 + 0xc);
    if (uVar3 == 0) {
      uVar3 = *(uint *)(iVar2 + 0xc);
    }
    *(uint *)(iVar2 + 0x48) = uVar3;
    *(undefined4 *)((int)param_1 + 0x105) = 1;
    *(undefined4 *)((int)param_1 + 0x109) = 0;
  }
  else {
    if ((*(int *)((int)param_1 + 0xe9) < 1) || (4 < *(int *)((int)param_1 + 0xe9))) {
      iVar2 = *param_1;
      *(undefined4 *)(iVar2 + 0x14) = 0x18;
      *(undefined4 *)(iVar2 + 0x18) = *(undefined4 *)((int)param_1 + 0xe9);
      *(undefined4 *)(iVar2 + 0x1c) = 4;
      (**(code **)*param_1)();
    }
    iVar2 = *(int *)((int)param_1 + 0xdd) * 8;
    *(int *)((int)param_1 + 0xfd) = (iVar2 + param_1[6] + -1) / iVar2;
    iVar2 = *(int *)((int)param_1 + 0xe1) * 8;
    *(int *)((int)param_1 + 0x101) = (iVar2 + param_1[7] + -1) / iVar2;
    *(undefined4 *)((int)param_1 + 0x105) = 0;
    piStack_10 = (int *)((int)param_1 + 0xed);
    for (iVar2 = 0; iVar2 < *(int *)((int)param_1 + 0xe9); iVar2 = iVar2 + 1) {
      iVar4 = *piStack_10;
      *(undefined4 *)(iVar4 + 0x34) = *(undefined4 *)(iVar4 + 8);
      *(int *)(iVar4 + 0x38) = *(int *)(iVar4 + 0xc);
      *(int *)(iVar4 + 0x3c) = *(int *)(iVar4 + 0x34) * *(int *)(iVar4 + 0xc);
      *(int *)(iVar4 + 0x40) = *(int *)(iVar4 + 0x34) << 3;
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
      if (10 < *(int *)((int)param_1 + 0x105) + iVar4) {
        *(undefined4 *)(*param_1 + 0x14) = 0xb;
        (**(code **)*param_1)();
      }
      while( true ) {
        if (iVar4 < 1) break;
        iVar1 = *(int *)((int)param_1 + 0x105);
        *(int *)((int)param_1 + 0x105) = *(int *)((int)param_1 + 0x105) + 1;
        *(int *)((int)param_1 + iVar1 * 4 + 0x109) = iVar2;
        iVar4 = iVar4 + -1;
      }
      piStack_10 = piStack_10 + 1;
    }
  }
  if (0 < param_1[0x31]) {
    iVar2 = param_1[0x31] * *(int *)((int)param_1 + 0xfd);
    if (0xfffe < iVar2) {
      iVar2 = 0xffff;
    }
    param_1[0x30] = iVar2;
  }
  return;
}

