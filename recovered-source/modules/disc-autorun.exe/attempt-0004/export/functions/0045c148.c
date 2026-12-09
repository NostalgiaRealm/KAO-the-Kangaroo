/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045c148 FUN_0045c148
 * Signature and identifiers may be inferred. Body: 0045c148-0045c1d6
 * Decompiler message: 
 */

int FUN_0045c148(int *param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int iStack_10;
  
  iStack_10 = param_3;
  if (param_1[4] != 0xcd) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  if ((uint)param_1[0x22] < (uint)param_1[0x1c]) {
    iVar1 = param_1[2];
    if (iVar1 != 0) {
      *(int *)(iVar1 + 4) = param_1[0x22];
      *(int *)(iVar1 + 8) = param_1[0x1c];
      (**(code **)param_1[2])();
    }
    iStack_10 = 0;
    (**(code **)(*(int *)((int)param_1 + 0x19a) + 4))(param_1,param_2,&iStack_10);
    param_1[0x22] = param_1[0x22] + param_3;
  }
  else {
    *(undefined4 *)(*param_1 + 0x14) = 0x77;
    (**(code **)(*param_1 + 4))(param_1,0xffffffff);
    param_3 = 0;
  }
  return param_3;
}

