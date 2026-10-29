/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438064 FUN_00438064
 * Signature and identifiers may be inferred. Body: 00438064-004380f5
 * Decompiler message: 
 */

void FUN_00438064(int *param_1,int *param_2,int *param_3)

{
  int *piVar1;
  int *piVar2;
  HBITMAP hbmMask;
  HBITMAP hbmImage;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  puStack_20 = (undefined1 *)0x43807f;
  piVar1 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',param_3);
  puStack_24 = &LAB_00438113;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_2c = (undefined1 *)0x43809c;
  puStack_20 = &stack0xfffffffc;
  piVar2 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX);
  puStack_30 = &LAB_004380f6;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = &stack0xfffffffc;
  FUN_00437d64(param_1);
  hbmMask = (HBITMAP)FUN_00437f40((int)param_1,param_3,piVar2);
  hbmImage = (HBITMAP)FUN_00437f40((int)param_1,param_2,piVar1);
  ImageList_Add((HIMAGELIST)param_1[0xc],hbmImage,hbmMask);
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_004380fd;
  puStack_30 = (undefined1 *)0x4380f5;
  FUN_00402e44(piVar2);
  return;
}

