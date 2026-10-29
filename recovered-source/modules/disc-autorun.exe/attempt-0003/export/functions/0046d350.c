/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046d350 FUN_0046d350
 * Signature and identifiers may be inferred. Body: 0046d350-0046d3f1
 * Decompiler message: 
 */

void FUN_0046d350(undefined4 param_1,int *param_2,char *param_3)

{
  undefined1 *puVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  uint *local_c;
  undefined *local_8;
  
  puStack_1c = &stack0xfffffffc;
  local_8 = (undefined *)0x0;
  local_c = (uint *)0x0;
  puStack_20 = &LAB_0046d3f2;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uVar3 = *param_2 == 0;
  puVar1 = &stack0xfffffffc;
  if ((bool)uVar3) {
    piVar2 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',param_3);
    *param_2 = (int)piVar2;
    puVar1 = puStack_1c;
  }
  puStack_1c = puVar1;
  FUN_0047098c(param_3,(int *)&local_c);
  reviewed_launcher_00470a30(param_3,&local_8);
  FUN_00403e78(local_c,(uint *)&DAT_0046d408);
  if ((bool)uVar3) {
    FUN_0044e604((uint *)"No GIF support!");
  }
  FUN_00403e78(local_c,(uint *)&DAT_0046d42c);
  if ((bool)uVar3) {
    reviewed_launcher_004704e8(param_1,param_2,local_8);
  }
  else {
    FUN_00470454(param_1,param_2,local_8);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0046d3f9;
  puStack_20 = (undefined1 *)0x46d3f1;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

