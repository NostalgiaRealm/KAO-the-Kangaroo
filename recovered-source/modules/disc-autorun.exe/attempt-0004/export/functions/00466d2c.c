/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466d2c FUN_00466d2c
 * Signature and identifiers may be inferred. Body: 00466d2c-00466dd9
 * Decompiler message: 
 */

uint FUN_00466d2c(int *param_1,undefined4 param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  uint uStack_10;
  
  uStack_10 = param_3;
  if (param_1[4] != 0x65) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  if ((uint)param_1[7] <= *(uint *)((int)param_1 + 0xd5)) {
    *(undefined4 *)(*param_1 + 0x14) = 0x77;
    (**(code **)(*param_1 + 4))(param_1,0xffffffff);
  }
  iVar1 = param_1[2];
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 4) = *(undefined4 *)((int)param_1 + 0xd5);
    *(int *)(iVar1 + 8) = param_1[7];
    (**(code **)param_1[2])();
  }
  if (*(int *)(*(int *)((int)param_1 + 0x141) + 0xc) != 0) {
    (**(code **)(*(int *)((int)param_1 + 0x141) + 4))();
  }
  uVar2 = param_1[7] - *(int *)((int)param_1 + 0xd5);
  if (uVar2 < param_3) {
    param_3 = uVar2;
  }
  uStack_10 = 0;
  (**(code **)(*(int *)((int)param_1 + 0x145) + 4))(param_1,param_2,&uStack_10);
  *(int *)((int)param_1 + 0xd5) = *(int *)((int)param_1 + 0xd5) + param_3;
  return param_3;
}

