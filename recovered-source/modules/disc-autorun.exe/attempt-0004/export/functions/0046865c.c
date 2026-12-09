/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046865c FUN_0046865c
 * Signature and identifiers may be inferred. Body: 0046865c-00468696
 * Decompiler message: 
 */

void FUN_0046865c(int *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)((int)param_1 + 0x149);
  if (param_2 != 0) {
    *(undefined4 *)(*param_1 + 0x14) = 4;
    (**(code **)*param_1)();
  }
  *(int *)(iVar1 + 0x30) = param_1[7];
  *(undefined4 *)(iVar1 + 0x34) = 0;
  *(undefined4 *)(iVar1 + 0x38) = 0;
  *(int *)(iVar1 + 0x3c) = *(int *)((int)param_1 + 0xe1) * 2;
  return;
}

