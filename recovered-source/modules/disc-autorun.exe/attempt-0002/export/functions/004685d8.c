/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004685d8 FUN_004685d8
 * Signature and identifiers may be inferred. Body: 004685d8-0046865b
 * Decompiler message: 
 */

void FUN_004685d8(int *param_1,int param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  puVar1 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0x40,param_3);
  *(undefined4 **)((int)param_1 + 0x145) = puVar1;
  *puVar1 = &LAB_00468500;
  if (param_1[0x2a] == 0) {
    if (param_2 == 0) {
      puVar1 = puVar1 + 6;
      iVar3 = param_1[0xf];
      for (iVar4 = 0; iVar4 < param_1[0xd]; iVar4 = iVar4 + 1) {
        uVar2 = (**(code **)(param_1[1] + 8))
                          (param_1,1,*(int *)(iVar3 + 0x1c) << 3,*(int *)(iVar3 + 0xc) << 3);
        *puVar1 = uVar2;
        puVar1 = puVar1 + 1;
        iVar3 = iVar3 + 0x54;
      }
    }
    else {
      *(undefined4 *)(*param_1 + 0x14) = 4;
      (**(code **)*param_1)();
    }
  }
  return;
}

