/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00419fcc FUN_00419fcc
 * Signature and identifiers may be inferred. Body: 00419fcc-0041a08e;0041a0a6-0041a0ef
 * Decompiler message: 
 */

void FUN_00419fcc(int *param_1,undefined *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_44;
  undefined1 *puStackY_40;
  undefined1 *puStackY_3c;
  undefined4 in_stack_ffffffc8;
  uint **ppuVar4;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  byte *local_18;
  uint *local_14;
  undefined1 local_10;
  int *local_c;
  uint *local_8;
  
  puStack_28 = &stack0xfffffffc;
  local_18 = (byte *)0x0;
  local_8 = (uint *)0x0;
  puStack_2c = &LAB_0041a0f0;
  puStack_30 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_30;
  FUN_004085f0(param_2,(int *)&local_8);
  FUN_00403fb0((int *)&local_8,1,1);
  iVar1 = FUN_00419a8c(DAT_0047b5c0,local_8);
  if (iVar1 == 0) {
    local_14 = local_8;
    local_10 = 0xb;
    ppuVar4 = &local_14;
    in_stack_ffffffc8 = 0;
    puStackY_3c = (undefined1 *)0x41a039;
    FUN_0040545c((undefined4 *)PTR_PTR_0047cddc,(int *)&local_18);
    puStackY_3c = (undefined1 *)0x41a048;
    uVar2 = FUN_0040b0b0((int)&DAT_00415400,'\x01',local_18,in_stack_ffffffc8,ppuVar4);
    puStackY_3c = (undefined1 *)0x41a04d;
    iVar1 = FUN_0040359c(uVar2);
  }
  puStackY_3c = (undefined1 *)0x41a052;
  piVar3 = (int *)(**(code **)(iVar1 + 0xc))(iVar1,1);
  puStackY_40 = &LAB_0041a08f;
  uStackY_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_44;
  piVar3[5] = (int)param_1;
  puStackY_3c = &stack0xfffffffc;
  local_c = piVar3;
  iVar1 = FUN_00403038(param_1,CONCAT22(extraout_var,0xfffc));
  piVar3[4] = iVar1;
  (**(code **)(*local_c + 0x48))(local_c,param_2);
  *in_FS_OFFSET = uStackY_44;
  puStackY_3c = (undefined1 *)0x41a0ae;
  FUN_00402e44((int *)param_1[1]);
  piVar3 = local_c;
  param_1[1] = (int)local_c;
  local_c[3] = (int)param_1;
  puStackY_3c = (undefined1 *)0x41a0c2;
  iVar1 = FUN_00403038(param_1,CONCAT22(extraout_var_00,0xfffd));
  piVar3[2] = iVar1;
  puStackY_3c = (undefined1 *)0x41a0d2;
  FUN_00403020(param_1,param_1,extraout_ECX);
  *in_FS_OFFSET = in_stack_ffffffc8;
  puStack_30 = &LAB_0041a0f7;
  FUN_00403ae8((int *)&local_18);
  FUN_00403ae8((int *)&local_8);
  return;
}

