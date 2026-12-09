/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004101b8 reviewed_launcher_004101b8
 * Signature and identifiers may be inferred. Body: 004101b8-00410210;00410218-00410225
 * Decompiler message: 
 */

void reviewed_launcher_004101b8(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x4101cf;
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_0040e3c8);
  if ((char)uVar1 != '\0') {
    puStack_10 = (undefined1 *)0x4101db;
    FUN_00410228(param_1);
    puStack_14 = &LAB_00410211;
    uStack_18 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_18;
    puStack_10 = &stack0xfffffffc;
    (**(code **)(*param_1 + 0x40))();
    (**(code **)(*param_1 + 0x3c))(param_1,param_2);
    *in_FS_OFFSET = uStack_18;
    puStack_10 = (undefined1 *)0x410222;
    puStack_14 = (undefined1 *)0x410210;
    FUN_004102e4(param_1);
    return;
  }
  puStack_10 = (undefined1 *)0x410222;
  FUN_0040fe70(param_1,param_2);
  return;
}

