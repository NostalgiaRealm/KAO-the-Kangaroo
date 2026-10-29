/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458228 FUN_00458228
 * Signature and identifiers may be inferred. Body: 00458228-004582d0;004582f3-0045830d
 * Decompiler message: 
 */

void FUN_00458228(int *param_1,undefined *param_2)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  undefined **ppuVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined *local_10;
  uint *local_c;
  int *local_8;
  
  puStack_20 = &stack0xfffffffc;
  local_c = (uint *)0x0;
  local_10 = (undefined *)0x0;
  puStack_24 = &LAB_0045830e;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  puStack_2c = (undefined1 *)0x458251;
  local_8 = param_1;
  FUN_004085f0(param_2,(int *)&local_10);
  puStack_2c = (undefined1 *)0x45825c;
  FUN_0040bb5c(local_10,(int *)&local_c);
  puStack_2c = (undefined1 *)0x45826e;
  FUN_00403fb0((int *)&local_c,1,1);
  uVar2 = extraout_ECX;
  for (ppuVar3 = (undefined **)PTR_PTR_0047bbb8; bVar4 = ppuVar3 == (undefined **)0x0, !bVar4;
      ppuVar3 = (undefined **)ppuVar3[2]) {
    puStack_2c = (undefined1 *)0x458285;
    FUN_00403e78((uint *)ppuVar3[1],local_c);
    uVar2 = extraout_ECX_00;
    if (bVar4) break;
  }
  if (ppuVar3 == (undefined **)0x0) {
    ppuVar3 = &PTR_PTR_0047bbac;
  }
  if (local_8[5] == 0) {
    puStack_2c = (undefined1 *)0x4582a9;
    iVar1 = FUN_00402e14((int *)*ppuVar3,'\x01',uVar2);
    local_8[5] = iVar1;
  }
  puStack_30 = &LAB_004582d1;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = &stack0xfffffffc;
  FUN_00410aa0(local_8,param_2);
  *in_FS_OFFSET = uStack_34;
  *in_FS_OFFSET = local_28;
  puStack_20 = &LAB_00458315;
  puStack_24 = (undefined1 *)0x45830d;
  FUN_00403b0c((int *)&local_10,2);
  return;
}

