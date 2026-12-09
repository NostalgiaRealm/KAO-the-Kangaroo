/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004662b0 FUN_004662b0
 * Signature and identifiers may be inferred. Body: 004662b0-0046630f
 * Decompiler message: 
 */

void FUN_004662b0(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar1 = param_1[5];
  iVar2 = *(int *)(iVar1 + 4);
  if (-iVar2 != -0x1000) {
    iVar4 = FUN_00459334();
    if (-iVar2 + 0x1000 != iVar4) {
      *(undefined4 *)(*param_1 + 0x14) = 0x24;
      (**(code **)*param_1)();
    }
  }
  uVar3 = *(undefined4 *)(iVar1 + 0x14);
  FUN_00459350();
  if ((*(byte *)(*(int *)(iVar1 + 0x14) + 0x12) & 0x10) != 0) {
    *(undefined4 *)(*param_1 + 0x14) = 0x24;
    (**(code **)*param_1)(param_1,(undefined4 *)*param_1,uVar3);
  }
  return;
}

