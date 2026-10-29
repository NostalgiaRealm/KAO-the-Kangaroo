/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045ac34 FUN_0045ac34
 * Signature and identifiers may be inferred. Body: 0045ac34-0045ace1
 * Decompiler message: 
 */

undefined4 FUN_0045ac34(int *param_1)

{
  int iVar1;
  
  if (((param_1[4] == 0xcd) || (param_1[4] == 0xce)) && (param_1[0xf] == 0)) {
    if ((uint)param_1[0x22] < (uint)param_1[0x1c]) {
      *(undefined4 *)(*param_1 + 0x14) = 0x42;
      (**(code **)*param_1)();
    }
    (**(code **)(*(int *)((int)param_1 + 0x196) + 4))();
    param_1[4] = 0xd2;
  }
  else if (param_1[4] == 0xcf) {
    param_1[4] = 0xd2;
  }
  else if (param_1[4] != 0xd2) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  do {
    if (*(int *)(*(int *)((int)param_1 + 0x1a6) + 0x14) != 0) {
      (**(code **)(param_1[5] + 0x18))();
      FUN_004661c0((int)param_1);
      return 1;
    }
    iVar1 = (*(code *)**(undefined4 **)((int)param_1 + 0x1a6))();
  } while (iVar1 != 0);
  return 0;
}

