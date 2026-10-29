/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004334cc FUN_004334cc
 * Signature and identifiers may be inferred. Body: 004334cc-00433543;0043356e-00433571
 * Decompiler message: 
 */

void FUN_004334cc(int *param_1,int param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  if (*(int *)(param_2 + 4) != 0) {
    puStack_10 = (undefined1 *)0x4334ee;
    FUN_00417acc(param_1[0x48]);
    puStack_14 = &LAB_00433567;
    uStack_18 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_18;
    puStack_1c = (undefined1 *)0x43350d;
    puStack_10 = &stack0xfffffffc;
    FUN_00417fa4((int *)param_1[0x48],*(int *)(param_2 + 4));
    puStack_20 = &LAB_00433544;
    uStack_24 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_24;
    puStack_1c = &stack0xfffffffc;
    (**(code **)(*param_1 + 0x84))();
    *in_FS_OFFSET = uStack_24;
    puStack_1c = &LAB_0043354b;
    puStack_20 = (undefined1 *)0x433543;
    FUN_00417fa4((int *)param_1[0x48],0);
    return;
  }
  return;
}

