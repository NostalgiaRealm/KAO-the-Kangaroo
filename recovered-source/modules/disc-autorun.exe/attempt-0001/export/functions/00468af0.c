/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00468af0 FUN_00468af0
 * Signature and identifiers may be inferred. Body: 00468af0-00468b95
 * Decompiler message: 
 */

void FUN_00468af0(int *param_1,int param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  if (param_2 != 0) {
    *(undefined4 *)(*param_1 + 0x14) = 4;
    (**(code **)*param_1)();
  }
  puVar1 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0x40,param_3);
  *(undefined4 **)((int)param_1 + 0x149) = puVar1;
  *puVar1 = FUN_0046865c;
  if (*(int *)(*(int *)((int)param_1 + 0x159) + 8) == 0) {
    puVar1[1] = FUN_004686d0;
    puVar1 = puVar1 + 2;
    iVar3 = param_1[0xf];
    for (iVar4 = 0; iVar4 < param_1[0xd]; iVar4 = iVar4 + 1) {
      uVar2 = (**(code **)(param_1[1] + 8))
                        (param_1,1,
                         (*(int *)(iVar3 + 0x1c) * 8 * *(int *)((int)param_1 + 0xdd)) /
                         *(int *)(iVar3 + 8),*(undefined4 *)((int)param_1 + 0xe1));
      *puVar1 = uVar2;
      puVar1 = puVar1 + 1;
      iVar3 = iVar3 + 0x54;
    }
  }
  else {
    puVar1[1] = FUN_00468830;
    FUN_004689d8((int)param_1);
  }
  return;
}

