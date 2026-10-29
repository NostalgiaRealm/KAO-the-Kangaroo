/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046a868 FUN_0046a868
 * Signature and identifiers may be inferred. Body: 0046a868-0046a8f5
 * Decompiler message: 
 */

void FUN_0046a868(int *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0x30);
  *(undefined4 **)((int)param_1 + 0x15d) = puVar1;
  *puVar1 = &LAB_0046a378;
  iVar2 = param_1[0x2f];
  if (iVar2 == 0) {
    puVar1[1] = &LAB_0046a584;
    puVar1[2] = &LAB_0046b3e4;
  }
  else if (iVar2 == 1) {
    puVar1[1] = &LAB_0046a584;
    puVar1[2] = &LAB_0046b7c8;
  }
  else if (iVar2 == 2) {
    puVar1[1] = &LAB_0046a6d8;
    puVar1[7] = &LAB_0046ba34;
  }
  else {
    *(undefined4 *)(*param_1 + 0x14) = 0x2f;
    (**(code **)*param_1)();
  }
  iVar2 = 0;
  puVar1 = puVar1 + 3;
  do {
    iVar2 = iVar2 + 1;
    *puVar1 = 0;
    puVar1[5] = 0;
    puVar1 = puVar1 + 1;
  } while (iVar2 < 4);
  return;
}

