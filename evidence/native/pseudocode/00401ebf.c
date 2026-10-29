// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401ebf

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00466f50(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined1 auStack_40 [64];
  
  (**(code **)(DAT_00565964 + 0x20))(DAT_00565964,1);
  if ((DAT_00565a94 != 0) && (-1 < *(short *)(DAT_00565a94 + 0x1a))) {
    iVar2 = *(int *)(DAT_00565964 + 0x18c);
    iVar1 = *(int *)(iVar2 + 0x38) + *(int *)(DAT_00565964 + 0x104) * 0x28;
    if (((*(uint *)(DAT_00565964 + 0x34) & 0x100000) == 0) || (*(int *)(DAT_00565964 + 0x10c) != 0))
    {
      uVar4 = 0;
    }
    else {
      uVar4 = DAT_00557d3c & 3;
    }
    if (*(int *)(iVar2 + 0x44) == 0) {
      if (uVar4 == 0) {
        thunk_FUN_00410ae0(param_1,*(int *)(iVar2 + 0x48) +
                                   ((*(int *)(DAT_00565964 + 0x100) + *(int *)(iVar1 + 0x24)) *
                                    *(int *)(iVar2 + 0x3c) + (int)*(short *)(DAT_00565a94 + 0x1a)) *
                                   0xc);
      }
      else {
        iVar3 = thunk_FUN_004ac660(DAT_00565964);
        thunk_FUN_00410b60(param_1,*(int *)(iVar2 + 0x48) +
                                   ((*(int *)(DAT_00565964 + 0x100) + *(int *)(iVar1 + 0x24)) *
                                    *(int *)(iVar2 + 0x3c) + (int)*(short *)(DAT_00565a94 + 0x1a)) *
                                   0xc,
                           *(int *)(iVar2 + 0x48) +
                           ((iVar3 + *(int *)(iVar1 + 0x24)) * *(int *)(iVar2 + 0x3c) +
                           (int)*(short *)(DAT_00565a94 + 0x1a)) * 0xc,
                           (float)uVar4 * (float)_DAT_004c7140);
      }
    }
    else if (uVar4 == 0) {
      thunk_FUN_00410960(param_1,*(int *)(iVar2 + 0x44) +
                                 ((*(int *)(DAT_00565964 + 0x100) + *(int *)(iVar1 + 0x24)) *
                                  *(int *)(iVar2 + 0x3c) + (int)*(short *)(DAT_00565a94 + 0x1a)) *
                                 0x14);
    }
    else {
      iVar3 = thunk_FUN_004ac660(DAT_00565964);
      thunk_FUN_004109f0(param_1,*(int *)(iVar2 + 0x44) +
                                 ((*(int *)(DAT_00565964 + 0x100) + *(int *)(iVar1 + 0x24)) *
                                  *(int *)(iVar2 + 0x3c) + (int)*(short *)(DAT_00565a94 + 0x1a)) *
                                 0x14,
                         *(int *)(iVar2 + 0x44) +
                         ((iVar3 + *(int *)(iVar1 + 0x24)) * *(int *)(iVar2 + 0x3c) +
                         (int)*(short *)(DAT_00565a94 + 0x1a)) * 0x14,
                         (float)uVar4 * (float)_DAT_004c7140);
    }
    thunk_FUN_0042cbd0(param_1,param_1,&DAT_004cde7c);
    thunk_FUN_0042dc50(auStack_40,DAT_00565964 + 0x144);
    thunk_FUN_0042cbd0(param_1,param_1,auStack_40);
    return;
  }
  thunk_FUN_0042cb20(param_1,DAT_00565964 + 0xb8);
  return;
}


