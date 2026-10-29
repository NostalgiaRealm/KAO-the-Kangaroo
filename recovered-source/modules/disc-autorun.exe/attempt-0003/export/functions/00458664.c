/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458664 reviewed_launcher_00458664
 * Signature and identifiers may be inferred. Body: 00458664-00458719
 * Decompiler message: 
 */

void reviewed_launcher_00458664(int *param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined1 uStack_a;
  undefined1 uStack_9;
  int *piStack_8;
  
  puStack_10 = (undefined1 *)0x458675;
  piStack_8 = param_1;
  uVar1 = FUN_00424734(param_1);
  *(undefined1 *)((int)piStack_8 + 0x241) = uVar1;
  puStack_10 = (undefined1 *)0x45868a;
  iVar2 = FUN_00402e14((int *)&PTR_reviewed_launcher_004117c4_0040e794,'\x01',extraout_ECX);
  piStack_8[0x8d] = iVar2;
  puStack_10 = (undefined1 *)0x45869b;
  uVar3 = FUN_00458a2c((int)piStack_8);
  uStack_9 = (undefined1)uVar3;
  uStack_a = (*(byte *)(piStack_8 + 8) & 0x10) != 0;
  puStack_10 = (undefined1 *)0x4586b6;
  FUN_00458a38((int)piStack_8,uStack_a);
  puStack_10 = (undefined1 *)0x4586cc;
  FUN_0041140c((int *)piStack_8[0x8d],&uStack_a,1);
  puStack_14 = &LAB_0045871a;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = &stack0xfffffffc;
  (**(code **)(*(int *)piStack_8[0x8c] + 0x68))((int *)piStack_8[0x8c],piStack_8[0x8d]);
  FUN_00411390((int *)piStack_8[0x8d],0);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00458721;
  puStack_14 = (undefined1 *)0x458719;
  FUN_00458a38((int)piStack_8,uStack_9);
  return;
}

