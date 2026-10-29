/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466adc FUN_00466adc
 * Signature and identifiers may be inferred. Body: 00466adc-00466cbe
 * Decompiler message: 
 */

void FUN_00466adc(int *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  int local_10;
  
  iVar1 = param_1[0xd];
  if (param_1[4] != 100) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0x12;
    *(int *)(iVar2 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  if ((iVar1 == 3) && (param_1[0xe] == 3)) {
    local_10 = 10;
  }
  else if (iVar1 < 5) {
    local_10 = iVar1 * 4 + 2;
  }
  else {
    local_10 = iVar1 * 6;
  }
  piVar3 = (int *)(**(code **)param_1[1])(param_1,0,local_10 * 0x24);
  param_1[0x29] = (int)piVar3;
  param_1[0x28] = local_10;
  if ((iVar1 == 3) && (param_1[0xe] == 3)) {
    piVar3 = FUN_00466a90(piVar3,3,0,1);
    puVar4 = FUN_00466a2c(piVar3,0,1,2,0,5);
    puVar4 = FUN_00466a2c(puVar4,2,1,1,0,0x3f);
    puVar4 = FUN_00466a2c(puVar4,1,1,1,0,0x3f);
    puVar4 = FUN_00466a2c(puVar4,0,6,2,0,0x3f);
    piVar3 = FUN_00466a2c(puVar4,0,1,1,2,0x3f);
    piVar3 = FUN_00466a90(piVar3,3,1,0);
    puVar4 = FUN_00466a2c(piVar3,2,1,0,1,0x3f);
    puVar4 = FUN_00466a2c(puVar4,1,1,0,1,0x3f);
    FUN_00466a2c(puVar4,0,1,0,1,0x3f);
  }
  else {
    piVar3 = FUN_00466a90(piVar3,iVar1,0,1);
    puVar4 = (undefined4 *)FUN_00466a54(piVar3,iVar1,1,2,0,5);
    puVar4 = (undefined4 *)FUN_00466a54(puVar4,iVar1,6,2,0,0x3f);
    piVar3 = (int *)FUN_00466a54(puVar4,iVar1,1,1,2,0x3f);
    piVar3 = FUN_00466a90(piVar3,iVar1,1,0);
    FUN_00466a54(piVar3,iVar1,1,0,1,0x3f);
  }
  return;
}

