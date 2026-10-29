/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457830 reviewed_launcher_00457830
 * Signature and identifiers may be inferred. Body: 00457830-0045789a
 * Decompiler message: 
 */

void reviewed_launcher_00457830(int *param_1,int *param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  int *piStack_8;
  
  puStack_18 = &stack0xfffffffc;
  iVar1 = param_1[3];
  uStack_14 = *(undefined4 *)(iVar1 + 0x238);
  uStack_10 = *(undefined4 *)(iVar1 + 0x23c);
  *(undefined4 *)(iVar1 + 0x238) = 0;
  *(undefined4 *)(iVar1 + 0x23c) = 0;
  puStack_1c = &LAB_0045789b;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  piStack_8 = param_1;
  FUN_00410100(param_1,param_2);
  *in_FS_OFFSET = uStack_20;
  iVar1 = piStack_8[3];
  *(undefined4 *)(iVar1 + 0x238) = uStack_14;
  *(undefined4 *)(iVar1 + 0x23c) = uStack_10;
  return;
}

