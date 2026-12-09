/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458120 reviewed_launcher_00458120
 * Signature and identifiers may be inferred. Body: 00458120-004581c8;004581eb-00458218
 * Decompiler message: 
 */

void reviewed_launcher_00458120(int *param_1,undefined *param_2)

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
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined *puStack_10;
  uint *puStack_c;
  int *piStack_8;
  
  puStack_20 = &stack0xfffffffc;
  puStack_c = (uint *)0x0;
  puStack_10 = (undefined *)0x0;
  puStack_24 = &LAB_00458219;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_2c = (undefined1 *)0x458149;
  piStack_8 = param_1;
  FUN_004085f0(param_2,(int *)&puStack_10);
  puStack_2c = (undefined1 *)0x458154;
  FUN_0040bb5c(puStack_10,(int *)&puStack_c);
  puStack_2c = (undefined1 *)0x458166;
  FUN_00403fb0((int *)&puStack_c,1,1);
  uVar2 = extraout_ECX;
  for (ppuVar3 = (undefined **)PTR_PTR_0047bbb8; bVar4 = ppuVar3 == (undefined **)0x0, !bVar4;
      ppuVar3 = (undefined **)ppuVar3[2]) {
    puStack_2c = (undefined1 *)0x45817d;
    FUN_00403e78((uint *)ppuVar3[1],puStack_c);
    uVar2 = extraout_ECX_00;
    if (bVar4) break;
  }
  if (ppuVar3 == (undefined **)0x0) {
    ppuVar3 = &PTR_PTR_0047bbac;
  }
  if (piStack_8[5] == 0) {
    puStack_2c = (undefined1 *)0x4581a1;
    iVar1 = FUN_00402e14((int *)*ppuVar3,'\x01',uVar2);
    piStack_8[5] = iVar1;
  }
  puStack_30 = &LAB_004581c9;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = &stack0xfffffffc;
  FUN_0041080c(piStack_8,param_2);
  *in_FS_OFFSET = uStack_34;
  puStack_2c = (undefined1 *)0x4581fe;
  (**(code **)(*(int *)piStack_8[3] + 0xb4))((int *)piStack_8[3],0x7ffffff0);
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00458220;
  puStack_24 = (undefined1 *)0x458218;
  FUN_00403b0c((int *)&puStack_10,2);
  return;
}

