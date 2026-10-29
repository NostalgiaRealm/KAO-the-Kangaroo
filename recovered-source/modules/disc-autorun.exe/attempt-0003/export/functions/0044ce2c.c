/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044ce2c FUN_0044ce2c
 * Signature and identifiers may be inferred. Body: 0044ce2c-0044cf1a
 * Decompiler message: 
 */

void FUN_0044ce2c(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  LONG local_24;
  LONG local_20;
  POINT local_1c;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  piVar1 = *(int **)(*(int *)(param_4 + -4) + 0x120);
  FUN_00417394((int *)piVar1[4],*(undefined4 *)(param_4 + -8));
  FUN_0040edd0(*param_1,param_1[3],&local_24);
  local_1c.x = local_24;
  local_1c.y = local_20;
  FUN_0040edd0(*param_1,param_1[1],&local_2c);
  local_14 = local_2c;
  local_10 = local_28;
  FUN_0040edd0(param_1[2],param_1[1],&local_34);
  local_c = local_34;
  local_8 = local_30;
  FUN_00417b20(piVar1,&local_1c,2);
  FUN_00417394((int *)piVar1[4],*(undefined4 *)(param_4 + -0xc));
  FUN_0040edd0(param_1[2],param_1[1],&local_24);
  local_1c.x = local_24;
  local_1c.y = local_20;
  FUN_0040edd0(param_1[2],param_1[3],&local_2c);
  local_14 = local_2c;
  local_10 = local_28;
  FUN_0040edd0(*param_1,param_1[3],&local_34);
  local_c = local_34;
  local_8 = local_30;
  FUN_00417b20(piVar1,&local_1c,2);
  return;
}

