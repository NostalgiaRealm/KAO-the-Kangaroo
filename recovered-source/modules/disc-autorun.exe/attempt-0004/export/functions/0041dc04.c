/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041dc04 reviewed_launcher_0041dc04
 * Signature and identifiers may be inferred. Body: 0041dc04-0041dc92;0041dcaa-0041dcb9
 * Decompiler message: 
 */

void reviewed_launcher_0041dc04(int *param_1,int *param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined1 auStack_e [2];
  ushort uStack_c;
  int *piStack_8;
  
  puStack_20 = (undefined1 *)0x41dc1d;
  piStack_8 = (int *)FUN_00402e14((int *)&PTR_reviewed_launcher_004117c4_0040e794,'\x01',param_3);
  puStack_24 = &LAB_0041dc93;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = &stack0xfffffffc;
  iVar1 = FUN_0041139c(param_2);
  iVar2 = FUN_00411380(param_2);
  (**(code **)*piStack_8)(piStack_8,iVar1 - iVar2);
  iVar1 = FUN_0041139c(piStack_8);
  FUN_004113d4(param_2,piStack_8[1],iVar1);
  FUN_004113d4(piStack_8,auStack_e,6);
  if (1 < uStack_c) {
    FUN_00418208();
  }
  FUN_0041dcbc((int)param_1,0,piStack_8);
  *in_FS_OFFSET = uStack_28;
  puStack_20 = (undefined1 *)0x41dcb3;
  (**(code **)(*param_1 + 0x10))(param_1,param_1);
  return;
}

