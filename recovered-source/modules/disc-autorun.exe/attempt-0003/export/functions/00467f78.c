/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00467f78 FUN_00467f78
 * Signature and identifiers may be inferred. Body: 00467f78-00468067
 * Decompiler message: 
 */

void FUN_00467f78(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  
  if (param_1[0x29] == 0) {
    if (4 < param_1[0xd]) {
      iVar1 = *param_1;
      *(undefined4 *)(iVar1 + 0x14) = 0x18;
      *(int *)(iVar1 + 0x18) = param_1[0xd];
      *(undefined4 *)(iVar1 + 0x1c) = 4;
      (**(code **)*param_1)();
    }
    *(int *)((int)param_1 + 0xe9) = param_1[0xd];
    piVar4 = (int *)((int)param_1 + 0xed);
    for (iVar1 = 0; iVar1 < param_1[0xd]; iVar1 = iVar1 + 1) {
      *piVar4 = iVar1 * 0x54 + param_1[0xf];
      piVar4 = piVar4 + 1;
    }
    *(undefined4 *)((int)param_1 + 0x131) = 0;
    *(undefined4 *)((int)param_1 + 0x135) = 0x3f;
    *(undefined4 *)((int)param_1 + 0x139) = 0;
    *(undefined4 *)((int)param_1 + 0x13d) = 0;
  }
  else {
    piVar4 = (int *)((int)param_1 + 0xed);
    piVar2 = (int *)(*(int *)(*(int *)((int)param_1 + 0x141) + 0x20) * 0x24 + param_1[0x29]);
    *(int *)((int)param_1 + 0xe9) = *piVar2;
    piVar3 = piVar2;
    for (iVar1 = 0; piVar3 = piVar3 + 1, iVar1 < *piVar2; iVar1 = iVar1 + 1) {
      *piVar4 = *piVar3 * 0x54 + param_1[0xf];
      piVar4 = piVar4 + 1;
    }
    *(int *)((int)param_1 + 0x131) = piVar2[5];
    *(int *)((int)param_1 + 0x135) = piVar2[6];
    *(int *)((int)param_1 + 0x139) = piVar2[7];
    *(int *)((int)param_1 + 0x13d) = piVar2[8];
  }
  return;
}

