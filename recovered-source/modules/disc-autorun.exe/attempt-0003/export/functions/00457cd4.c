/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457cd4 reviewed_launcher_00457cd4
 * Signature and identifiers may be inferred. Body: 00457cd4-00457d17
 * Decompiler message: 
 */

void reviewed_launcher_00457cd4(int *param_1,char *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x457ce8;
  FUN_00457c78((int)param_1,'\0');
  puStack_14 = &LAB_00457d18;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = &stack0xfffffffc;
  FUN_00410bdc(param_1,param_2);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00457d1f;
  puStack_14 = (undefined1 *)0x457d17;
  FUN_00457c78((int)param_1,'\x01');
  return;
}

