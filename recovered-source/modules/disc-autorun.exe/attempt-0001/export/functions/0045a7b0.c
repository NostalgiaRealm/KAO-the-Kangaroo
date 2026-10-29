/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045a7b0 FUN_0045a7b0
 * Signature and identifiers may be inferred. Body: 0045a7b0-0045a876
 * Decompiler message: 
 */

void FUN_0045a7b0(int *param_1,int param_2,int param_3)

{
  int iVar1;
  
  param_1[1] = 0;
  if (param_2 != 0x3d) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 10;
    *(undefined4 *)(iVar1 + 0x18) = 0x3d;
    *(int *)(iVar1 + 0x1c) = param_2;
    (**(code **)*param_1)();
  }
  if (param_3 != 0x1c2) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x13;
    *(undefined4 *)(iVar1 + 0x18) = 0x1c2;
    *(int *)(iVar1 + 0x1c) = param_3;
    (**(code **)*param_1)();
  }
  iVar1 = *param_1;
  FUN_004592ec();
  *param_1 = iVar1;
  param_1[3] = 1;
  FUN_0045b814(param_1);
  param_1[2] = 0;
  param_1[5] = 0;
  FUN_004592ec();
  FUN_004592ec();
  FUN_004592ec();
  FUN_004660e0((int)param_1);
  FUN_0045be64((int)param_1);
  param_1[4] = 200;
  return;
}

