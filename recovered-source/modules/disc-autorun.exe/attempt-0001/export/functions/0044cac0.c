/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044cac0 FUN_0044cac0
 * Signature and identifiers may be inferred. Body: 0044cac0-0044cb4b;0044cb53-0044cbb1
 * Decompiler message: 
 */

void FUN_0044cac0(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 *local_10;
  int *local_c;
  int local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_10 = (undefined4 *)0x0;
  puStack_1c = &LAB_0044cbb2;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  local_8 = param_1;
  if (*(int *)(*(int *)(param_1 + 0x128) + 4) == 0) {
    puStack_24 = (undefined1 *)0x44caf8;
    puStack_18 = &stack0xfffffffc;
    local_c = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',param_3);
    puStack_28 = &LAB_0044cb4c;
    uStack_2c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_2c;
    puStack_24 = &stack0xfffffffc;
    (**(code **)(*local_c + 0x40))(local_c,*(undefined4 *)(local_8 + 0x38));
    (**(code **)(*local_c + 0x34))(local_c,*(undefined4 *)(local_8 + 0x3c));
    FUN_00419f1c(*(int **)(local_8 + 0x128),local_c);
    *in_FS_OFFSET = uStack_2c;
    puStack_24 = (undefined1 *)0x44cb53;
    puStack_28 = (undefined1 *)0x44cb4b;
    FUN_00402e44(local_c);
    return;
  }
  piVar2 = *(int **)(*(int *)(param_1 + 0x128) + 4);
  puStack_24 = (undefined1 *)0x44cb6c;
  uVar1 = FUN_00402fbc(piVar2,(int)&PTR_FUN_00416038);
  if ((char)uVar1 == '\0') {
    puStack_24 = (undefined1 *)0x44cb88;
    FUN_0040545c((undefined4 *)PTR_PTR_0047caac,(int *)&local_10);
    puStack_24 = (undefined1 *)0x44cb97;
    piVar2 = FUN_0040b074((int *)&DAT_0040e188,'\x01',local_10);
    puStack_24 = (undefined1 *)0x44cb9c;
    FUN_0040359c(piVar2);
  }
  else {
    puStack_24 = (undefined1 *)0x44cb77;
    FUN_0041c4a0(piVar2);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0044cbb9;
  puStack_1c = (undefined1 *)0x44cbb1;
  FUN_00403ae8((int *)&local_10);
  return;
}

