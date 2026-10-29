/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045b440 FUN_0045b440
 * Signature and identifiers may be inferred. Body: 0045b440-0045b588
 * Decompiler message: 
 */

int FUN_0045b440(int *param_1,int *param_2,uint param_3,int param_4,uint param_5)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = param_3 + param_5;
  if ((((uint)param_2[1] < uVar3) || ((uint)param_2[3] < param_5)) || (*param_2 == 0)) {
    *(undefined4 *)(*param_1 + 0x14) = 0x14;
    (**(code **)*param_1)();
  }
  if ((param_3 < (uint)param_2[6]) || ((uint)(param_2[6] + param_2[4]) < uVar3)) {
    if (param_2[10] == 0) {
      *(undefined4 *)(*param_1 + 0x14) = 0x44;
      (**(code **)*param_1)();
    }
    if (param_2[9] != 0) {
      FUN_0045b2e4(param_1,param_2,1);
      param_2[9] = 0;
    }
    if ((uint)param_2[6] < param_3) {
      param_2[6] = param_3;
    }
    else {
      iVar1 = uVar3 - param_2[4];
      if (iVar1 < 0) {
        iVar1 = 0;
      }
      param_2[6] = iVar1;
    }
    FUN_0045b2e4(param_1,param_2,0);
  }
  if ((uint)param_2[7] < uVar3) {
    if ((uint)param_2[7] < param_3) {
      uVar2 = param_3;
      if (param_4 != 0) {
        *(undefined4 *)(*param_1 + 0x14) = 0x14;
        (**(code **)*param_1)();
      }
    }
    else {
      uVar2 = param_2[7];
    }
    if (param_4 != 0) {
      param_2[7] = uVar3;
    }
    if (param_2[8] == 0) {
      if (param_4 == 0) {
        *(undefined4 *)(*param_1 + 0x14) = 0x14;
        (**(code **)*param_1)();
      }
    }
    else {
      iVar1 = param_2[6];
      for (uVar2 = uVar2 - iVar1; uVar2 < uVar3 - iVar1; uVar2 = uVar2 + 1) {
        FUN_004592ec();
      }
    }
  }
  if (param_4 != 0) {
    param_2[9] = 1;
  }
  return (param_3 - param_2[6]) * 4 + *param_2;
}

