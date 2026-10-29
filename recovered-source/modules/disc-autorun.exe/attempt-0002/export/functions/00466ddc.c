/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466ddc FUN_00466ddc
 * Signature and identifiers may be inferred. Body: 00466ddc-00466e94
 * Decompiler message: 
 */

uint FUN_00466ddc(int *param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  
  if (param_1[4] != 0x66) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0x12;
    *(int *)(iVar2 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  if (*(uint *)((int)param_1 + 0xd5) < (uint)param_1[7]) {
    iVar2 = param_1[2];
    if (iVar2 != 0) {
      *(undefined4 *)(iVar2 + 4) = *(undefined4 *)((int)param_1 + 0xd5);
      *(int *)(iVar2 + 8) = param_1[7];
      (**(code **)param_1[2])();
    }
    if (*(int *)(*(int *)((int)param_1 + 0x141) + 0xc) != 0) {
      (**(code **)(*(int *)((int)param_1 + 0x141) + 4))();
    }
    uVar1 = *(int *)((int)param_1 + 0xe1) * 8;
    if (param_3 < uVar1) {
      *(undefined4 *)(*param_1 + 0x14) = 0x15;
      (**(code **)*param_1)();
    }
    iVar2 = (**(code **)(*(int *)((int)param_1 + 0x14d) + 4))(param_1,param_2);
    if (iVar2 == 0) {
      uVar1 = 0;
    }
    else {
      *(int *)((int)param_1 + 0xd5) = *(int *)((int)param_1 + 0xd5) + uVar1;
    }
  }
  else {
    *(undefined4 *)(*param_1 + 0x14) = 0x77;
    (**(code **)(*param_1 + 4))(param_1,0xffffffff);
    uVar1 = 0;
  }
  return uVar1;
}

