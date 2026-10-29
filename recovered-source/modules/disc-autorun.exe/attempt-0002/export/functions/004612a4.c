/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004612a4 FUN_004612a4
 * Signature and identifiers may be inferred. Body: 004612a4-004613ca
 * Decompiler message: 
 */

void FUN_004612a4(int param_1,undefined4 param_2,uint *param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0x19a);
  if (*(int *)(iVar1 + 0x30) == 0) {
    iVar2 = (**(code **)(*(int *)(param_1 + 0x19e) + 0xc))
                      (param_1,*(undefined4 *)(iVar1 + 0x38 + *(int *)(iVar1 + 0x40) * 4));
    if (iVar2 == 0) {
      return;
    }
    *(undefined4 *)(iVar1 + 0x30) = 1;
    *(int *)(iVar1 + 0x4c) = *(int *)(iVar1 + 0x4c) + 1;
  }
  iVar2 = *(int *)(iVar1 + 0x44);
  if (iVar2 != 0) {
    if (iVar2 == 1) goto LAB_00461362;
    if (iVar2 != 2) {
      return;
    }
    (**(code **)(*(int *)(param_1 + 0x1a2) + 4))
              (param_1,*(undefined4 *)(iVar1 + 0x38 + *(int *)(iVar1 + 0x40) * 4),iVar1 + 0x34,
               param_4,param_3,param_2,*(undefined4 *)(iVar1 + 0x48));
    if (*(uint *)(iVar1 + 0x34) < *(uint *)(iVar1 + 0x48)) {
      return;
    }
    *(undefined4 *)(iVar1 + 0x44) = 0;
    if (param_4 <= *param_3) {
      return;
    }
  }
  *(undefined4 *)(iVar1 + 0x34) = 0;
  *(int *)(iVar1 + 0x48) = *(int *)(param_1 + 0x12e) + -1;
  if (*(int *)(iVar1 + 0x4c) == *(int *)(param_1 + 0x132)) {
    FUN_00461100(param_1);
  }
  *(undefined4 *)(iVar1 + 0x44) = 1;
LAB_00461362:
  (**(code **)(*(int *)(param_1 + 0x1a2) + 4))
            (param_1,*(undefined4 *)(iVar1 + 0x38 + *(int *)(iVar1 + 0x40) * 4),iVar1 + 0x34,param_4
             ,param_3,param_2,*(undefined4 *)(iVar1 + 0x48));
  if (*(uint *)(iVar1 + 0x48) <= *(uint *)(iVar1 + 0x34)) {
    if (*(int *)(iVar1 + 0x4c) == 1) {
      FUN_00461004(param_1);
    }
    *(uint *)(iVar1 + 0x40) = *(uint *)(iVar1 + 0x40) ^ 1;
    *(undefined4 *)(iVar1 + 0x30) = 0;
    *(int *)(iVar1 + 0x34) = *(int *)(param_1 + 0x12e) + 1;
    *(int *)(iVar1 + 0x48) = *(int *)(param_1 + 0x12e) + 2;
    *(undefined4 *)(iVar1 + 0x44) = 2;
  }
  return;
}

