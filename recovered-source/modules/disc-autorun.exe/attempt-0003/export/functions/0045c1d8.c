/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045c1d8 FUN_0045c1d8
 * Signature and identifiers may be inferred. Body: 0045c1d8-0045c280
 * Decompiler message: 
 */

uint FUN_0045c1d8(int *param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  
  if (param_1[4] != 0xce) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0x12;
    *(int *)(iVar2 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  if ((uint)param_1[0x22] < (uint)param_1[0x1c]) {
    iVar2 = param_1[2];
    if (iVar2 != 0) {
      *(int *)(iVar2 + 4) = param_1[0x22];
      *(int *)(iVar2 + 8) = param_1[0x1c];
      (**(code **)param_1[2])();
    }
    uVar1 = *(int *)((int)param_1 + 0x12a) * *(int *)((int)param_1 + 0x12e);
    if (param_3 <= uVar1 && uVar1 - param_3 != 0) {
      *(undefined4 *)(*param_1 + 0x14) = 0x15;
      (**(code **)*param_1)();
    }
    iVar2 = (**(code **)(*(int *)((int)param_1 + 0x19e) + 0xc))(param_1,param_2);
    if (iVar2 == 0) {
      uVar1 = 0;
    }
    else {
      param_1[0x22] = param_1[0x22] + uVar1;
    }
  }
  else {
    *(undefined4 *)(*param_1 + 0x14) = 0x77;
    (**(code **)(*param_1 + 4))(param_1,0xffffffff);
    uVar1 = 0;
  }
  return uVar1;
}

