/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004613ec FUN_004613ec
 * Signature and identifiers may be inferred. Body: 004613ec-004614c8
 * Decompiler message: 
 */

void FUN_004613ec(int *param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iStack_1c;
  int iStack_14;
  
  puVar1 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0x50);
  *(undefined4 **)((int)param_1 + 0x19a) = puVar1;
  *puVar1 = &LAB_004611c4;
  if (param_2 != 0) {
    *(undefined4 *)(*param_1 + 0x14) = 4;
    (**(code **)*param_1)();
  }
  if (*(int *)(*(int *)((int)param_1 + 0x1b6) + 8) == 0) {
    iStack_14 = *(int *)((int)param_1 + 0x12e);
  }
  else {
    if (*(int *)((int)param_1 + 0x12e) < 2) {
      *(undefined4 *)(*param_1 + 0x14) = 0x2e;
      (**(code **)*param_1)();
    }
    FUN_00460df4((int)param_1);
    iStack_14 = *(int *)((int)param_1 + 0x12e) + 2;
  }
  iStack_1c = 0;
  iVar3 = param_1[0x35];
  puVar1 = puVar1 + 2;
  for (; iStack_1c < param_1[8]; iStack_1c = iStack_1c + 1) {
    uVar2 = (**(code **)(param_1[1] + 8))
                      (param_1,1,*(int *)(iVar3 + 0x1c) * *(int *)(iVar3 + 0x24),
                       ((*(int *)(iVar3 + 0xc) * *(int *)(iVar3 + 0x24)) /
                       *(int *)((int)param_1 + 0x12e)) * iStack_14);
    *puVar1 = uVar2;
    puVar1 = puVar1 + 1;
    iVar3 = iVar3 + 0x54;
  }
  return;
}

