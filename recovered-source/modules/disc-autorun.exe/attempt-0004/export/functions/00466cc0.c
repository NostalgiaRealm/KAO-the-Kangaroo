/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466cc0 FUN_00466cc0
 * Signature and identifiers may be inferred. Body: 00466cc0-00466d2a
 * Decompiler message: 
 */

void FUN_00466cc0(int *param_1,int param_2)

{
  int iVar1;
  
  if (param_1[4] != 100) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  if (param_2 != 0) {
    FUN_00466f60((int)param_1,0);
  }
  (**(code **)(*param_1 + 0x10))();
  (**(code **)(param_1[5] + 8))();
  FUN_0046712c(param_1);
  (*(code *)**(undefined4 **)((int)param_1 + 0x141))();
  *(undefined4 *)((int)param_1 + 0xd5) = 0;
  iVar1 = 0x66;
  if (param_1[0x2a] == 0) {
    iVar1 = 0x65;
  }
  param_1[4] = iVar1;
  return;
}

