/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004120e0 FUN_004120e0
 * Signature and identifiers may be inferred. Body: 004120e0-0041219f;004121b2-004121b8
 * Decompiler message: 
 */

void FUN_004120e0(int param_1,char *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  uint uVar3;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  code *in_stack_0000000c;
  undefined4 in_stack_00000010;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  uint local_10;
  int *local_c;
  int local_8;
  
  puStack_18 = (undefined1 *)0x4120f9;
  local_8 = param_1;
  uVar1 = FUN_00407f54(param_2,*(char **)(param_1 + 0x70));
  if (((char)uVar1 != '\0') && (in_stack_0000000c._2_2_ != 0)) {
    puStack_18 = (undefined1 *)0x412114;
    uVar2 = FUN_00413c2c(local_8,extraout_EDX,extraout_ECX);
    uVar3 = extraout_ECX_00;
    if ((char)uVar2 != '\n') {
      *(int *)(local_8 + 0x10) = *(int *)(local_8 + 0x10) + -1;
      puStack_18 = (undefined1 *)0x412126;
      FUN_00413d8c(local_8,extraout_EDX_00,extraout_ECX_00);
      *(undefined1 *)(local_8 + 0x74) = 1;
      puStack_18 = (undefined1 *)0x412132;
      FUN_0041201c();
      uVar3 = extraout_ECX_01;
    }
    puStack_18 = (undefined1 *)0x41213e;
    local_c = (int *)FUN_00402e14((int *)&PTR_reviewed_launcher_004117c4_0040e794,'\x01',uVar3);
    puStack_1c = &LAB_004121a0;
    uStack_20 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_20;
    puStack_18 = &stack0xfffffffc;
    FUN_00412488(local_8,&local_10,4);
    (**(code **)*local_c)(local_c,local_10);
    FUN_00412488(local_8,(undefined4 *)local_c[1],local_10);
    *(undefined1 *)(local_8 + 0x74) = 1;
    (*in_stack_0000000c)(in_stack_00000010,local_c);
    *in_FS_OFFSET = uStack_20;
    puStack_18 = &DAT_004121a7;
    puStack_1c = (undefined1 *)0x41219f;
    FUN_00402e44(local_c);
    return;
  }
  return;
}

