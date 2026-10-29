/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00419f1c FUN_00419f1c
 * Signature and identifiers may be inferred. Body: 00419f1c-00419fab;00419fc3-00419fc8
 * Decompiler message: 
 */

void FUN_00419f1c(int *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  int *piStack_18;
  int *local_8;
  
  local_8 = (int *)0x0;
  if (param_2 != (undefined4 *)0x0) {
    piStack_18 = (int *)0x419f37;
    iVar1 = FUN_00402d8c(param_2);
    piStack_18 = (int *)0x419f3c;
    local_8 = (int *)(**(code **)(iVar1 + 0xc))(iVar1,1);
    piStack_18 = (int *)0x419f49;
    (**(code **)(*local_8 + 8))(local_8,param_2);
    local_8[3] = (int)param_1;
    puStack_1c = (undefined1 *)0x419f5b;
    piStack_18 = local_8;
    iVar1 = FUN_00403038(param_1,CONCAT22(extraout_var,0xfffd));
    piStack_18[2] = iVar1;
    local_8[5] = (int)param_1;
    puStack_1c = (undefined1 *)0x419f73;
    piStack_18 = local_8;
    iVar1 = FUN_00403038(param_1,CONCAT22((short)((uint)iVar1 >> 0x10),0xfffc));
    piStack_18[4] = iVar1;
  }
  puStack_1c = &LAB_00419fac;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  piStack_18 = (int *)&stack0xfffffffc;
  FUN_00402e44((int *)param_1[1]);
  param_1[1] = (int)local_8;
  FUN_00403020(param_1,param_1,extraout_ECX);
  *in_FS_OFFSET = uStack_20;
  return;
}

