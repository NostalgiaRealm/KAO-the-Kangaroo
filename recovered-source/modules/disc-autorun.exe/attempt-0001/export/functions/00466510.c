/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466510 FUN_00466510
 * Signature and identifiers may be inferred. Body: 00466510-004665fe
 * Decompiler message: 
 */

void FUN_00466510(int *param_1)

{
  int iVar1;
  int *piVar2;
  
  if (param_1[4] != 100) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  if (param_1[0xf] == 0) {
    iVar1 = (**(code **)param_1[1])(param_1,0,0x348);
    param_1[0xf] = iVar1;
  }
  param_1[0xc] = 8;
  FUN_0046644c(param_1,0x4b,1);
  FUN_004664b8((int)param_1);
  iVar1 = 0;
  piVar2 = param_1 + 0x1c;
  do {
    *(undefined1 *)piVar2 = 0;
    *(undefined1 *)(piVar2 + 4) = 1;
    *(undefined1 *)(piVar2 + 8) = 5;
    iVar1 = iVar1 + 1;
    piVar2 = (int *)((int)piVar2 + 1);
  } while (iVar1 < 0x10);
  param_1[0x29] = 0;
  param_1[0x28] = 0;
  param_1[0x2a] = 0;
  param_1[0x2b] = 0;
  param_1[0x2c] = 0;
  if (8 < param_1[0xc]) {
    param_1[0x2c] = 1;
  }
  param_1[0x2d] = 0;
  param_1[0x2e] = 0;
  param_1[0x2f] = 0;
  param_1[0x30] = 0;
  param_1[0x31] = 0;
  *(undefined1 *)(param_1 + 0x33) = 0;
  *(undefined2 *)((int)param_1 + 0xcd) = 1;
  *(undefined2 *)((int)param_1 + 0xcf) = 1;
  FUN_00466600(param_1);
  return;
}

