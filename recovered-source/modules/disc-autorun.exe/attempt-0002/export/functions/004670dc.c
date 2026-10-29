/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004670dc FUN_004670dc
 * Signature and identifiers may be inferred. Body: 004670dc-0046712b
 * Decompiler message: 
 */

void FUN_004670dc(int *param_1)

{
  int iVar1;
  
  if (param_1[4] != 100) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  (**(code **)(*param_1 + 0x10))();
  (**(code **)(param_1[5] + 8))();
  FUN_0046797c((int)param_1);
  (**(code **)(*(int *)((int)param_1 + 0x151) + 0x14))();
  (**(code **)(param_1[5] + 0x10))();
  FUN_004661c0((int)param_1);
  return;
}

