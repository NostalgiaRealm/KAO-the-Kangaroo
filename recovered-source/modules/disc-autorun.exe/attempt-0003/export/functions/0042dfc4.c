/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042dfc4 FUN_0042dfc4
 * Signature and identifiers may be inferred. Body: 0042dfc4-0042e05c
 * Decompiler message: 
 */

void FUN_0042dfc4(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  uint *local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_8 = (uint *)0x0;
  puStack_1c = &LAB_0042e05d;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_0043756c_00436db4);
  if ((char)uVar1 == '\0') {
    FUN_0040ff54(param_1,param_2);
  }
  else {
    uVar1 = (**(code **)(*param_1 + 0x4c))();
    FUN_004376a8(param_2,uVar1);
    FUN_00437758(param_2,(uint *)param_1[0x1c]);
    FUN_0042c2bc((int)param_1,(int *)&local_8);
    FUN_004375e8(param_2,local_8);
    FUN_00437874(param_2,CONCAT31((int3)((uint)extraout_EDX >> 8),
                                  *(undefined1 *)((int)param_1 + 0x47)));
    (**(code **)(*param_2 + 0x34))();
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0042e064;
  puStack_1c = (undefined1 *)0x42e05c;
  FUN_00403ae8((int *)&local_8);
  return;
}

