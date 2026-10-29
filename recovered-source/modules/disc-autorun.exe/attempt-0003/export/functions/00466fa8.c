/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466fa8 FUN_00466fa8
 * Signature and identifiers may be inferred. Body: 00466fa8-00467081
 * Decompiler message: 
 */

void FUN_00466fa8(int *param_1)

{
  int iVar1;
  uint uVar2;
  
  if ((param_1[4] == 0x65) || (param_1[4] == 0x66)) {
    if (*(uint *)((int)param_1 + 0xd5) < (uint)param_1[7]) {
      *(undefined4 *)(*param_1 + 0x14) = 0x42;
      (**(code **)*param_1)();
    }
    (**(code **)(*(int *)((int)param_1 + 0x141) + 8))();
  }
  else if (param_1[4] != 0x67) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  while (*(int *)(*(int *)((int)param_1 + 0x141) + 0x10) == 0) {
    (*(code *)**(undefined4 **)((int)param_1 + 0x141))();
    for (uVar2 = 0; uVar2 < *(uint *)((int)param_1 + 0xe5); uVar2 = uVar2 + 1) {
      iVar1 = param_1[2];
      if (iVar1 != 0) {
        *(uint *)(iVar1 + 4) = uVar2;
        *(undefined4 *)(iVar1 + 8) = *(undefined4 *)((int)param_1 + 0xe5);
        (**(code **)param_1[2])();
      }
      iVar1 = (**(code **)(*(int *)((int)param_1 + 0x14d) + 4))(param_1,0);
      if (iVar1 == 0) {
        *(undefined4 *)(*param_1 + 0x14) = 0x16;
        (**(code **)*param_1)();
      }
    }
    (**(code **)(*(int *)((int)param_1 + 0x141) + 8))();
  }
  (**(code **)(*(int *)((int)param_1 + 0x151) + 0x10))();
  (**(code **)(param_1[5] + 0x10))();
  FUN_004661c0((int)param_1);
  return;
}

