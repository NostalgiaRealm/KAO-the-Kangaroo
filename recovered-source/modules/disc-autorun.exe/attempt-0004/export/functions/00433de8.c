/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00433de8 reviewed_launcher_00433de8
 * Signature and identifiers may be inferred. Body: 00433de8-00433e62
 * Decompiler message: 
 */

void reviewed_launcher_00433de8(int *param_1,int param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x433e00;
  FUN_00417acc(param_1[0x7c]);
  puStack_14 = &LAB_00433e86;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_1c = (undefined1 *)0x433e1e;
  puStack_10 = &stack0xfffffffc;
  FUN_00417fa4((int *)param_1[0x7c],param_2);
  puStack_20 = &LAB_00433e63;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = &stack0xfffffffc;
  FUN_0042b068(param_1[0x7c]);
  (**(code **)(*param_1 + 0xb4))();
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00433e6a;
  puStack_20 = (undefined1 *)0x433e62;
  FUN_00417fa4((int *)param_1[0x7c],0);
  return;
}

