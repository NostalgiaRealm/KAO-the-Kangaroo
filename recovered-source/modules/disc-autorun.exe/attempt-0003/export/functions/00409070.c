/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00409070 FUN_00409070
 * Signature and identifiers may be inferred. Body: 00409070-004090cb
 * Decompiler message: 
 */

void FUN_00409070(undefined2 *param_1,undefined2 *param_2,undefined2 *param_3,undefined2 *param_4,
                 undefined4 param_5,undefined4 param_6)

{
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  ushort *puVar1;
  uint local_10 [2];
  ushort local_8;
  ushort local_6;
  
  puVar1 = &local_8;
  FUN_00408fc0(local_10,param_2,param_3,(double)CONCAT44(param_6,param_5));
  FUN_00407da4(local_10[0],CONCAT22(extraout_var,60000),&local_6,puVar1);
  FUN_00407da4((uint)local_6,CONCAT22(extraout_var_00,0x3c),param_1,param_2);
  FUN_00407da4((uint)local_8,CONCAT22(extraout_var_01,1000),param_3,param_4);
  return;
}

