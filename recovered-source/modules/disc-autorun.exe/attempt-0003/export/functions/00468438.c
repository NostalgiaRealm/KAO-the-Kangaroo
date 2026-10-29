/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00468438 FUN_00468438
 * Signature and identifiers may be inferred. Body: 00468438-004684ff
 * Decompiler message: 
 */

void FUN_00468438(int *param_1,int param_2)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0x24);
  *(undefined4 **)((int)param_1 + 0x141) = puVar1;
  *puVar1 = FUN_00468218;
  puVar1[1] = FUN_004683b4;
  puVar1[2] = FUN_004683dc;
  puVar1[4] = 0;
  FUN_004679c8(param_1);
  if (param_1[0x29] == 0) {
    *(undefined4 *)((int)param_1 + 0xd9) = 0;
    param_1[0x28] = 1;
  }
  else {
    FUN_00467b90(param_1);
  }
  if (*(int *)((int)param_1 + 0xd9) != 0) {
    param_1[0x2c] = 1;
  }
  if (param_2 == 0) {
    puVar1[5] = 0;
  }
  else if (param_1[0x2c] == 0) {
    puVar1[5] = 2;
  }
  else {
    puVar1[5] = 1;
  }
  puVar1[8] = 0;
  puVar1[6] = 0;
  if (param_1[0x2c] == 0) {
    puVar1[7] = param_1[0x28];
  }
  else {
    puVar1[7] = param_1[0x28] * 2;
  }
  return;
}

