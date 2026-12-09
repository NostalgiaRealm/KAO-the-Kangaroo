/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046712c FUN_0046712c
 * Signature and identifiers may be inferred. Body: 0046712c-004671d8
 * Decompiler message: 
 */

void FUN_0046712c(int *param_1)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar1;
  
  FUN_00468438(param_1,0);
  if (param_1[0x2a] == 0) {
    FUN_00469804(param_1);
    FUN_0046a1f0(param_1);
    FUN_00468af0(param_1,0,extraout_ECX);
  }
  FUN_0046a868(param_1);
  if (param_1[0x2b] == 0) {
    if (*(int *)((int)param_1 + 0xd9) == 0) {
      FUN_0046c8a0((int)param_1);
    }
    else {
      FUN_0046b3a0((int)param_1);
    }
  }
  else {
    *(undefined4 *)(*param_1 + 0x14) = 1;
    (**(code **)*param_1)();
  }
  if ((param_1[0x28] < 2) && (param_1[0x2c] == 0)) {
    iVar1 = 0;
  }
  else {
    iVar1 = 1;
  }
  FUN_00469300((int)param_1,iVar1);
  FUN_004685d8(param_1,0,extraout_ECX_00);
  FUN_0046797c((int)param_1);
  (**(code **)(param_1[1] + 0x18))();
  (**(code **)(*(int *)((int)param_1 + 0x151) + 4))();
  return;
}

