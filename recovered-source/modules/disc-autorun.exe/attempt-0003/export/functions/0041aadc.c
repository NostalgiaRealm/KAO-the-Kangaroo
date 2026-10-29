/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041aadc reviewed_launcher_0041aadc
 * Signature and identifiers may be inferred. Body: 0041aadc-0041ab49
 * Decompiler message: 
 */

void reviewed_launcher_0041aadc(int *param_1,undefined *param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined *puStack_c;
  uint *puStack_8;
  
  puStack_1c = &stack0xfffffffc;
  puStack_8 = (uint *)0x0;
  puStack_c = (undefined *)0x0;
  uVar2 = 1;
  puStack_20 = &LAB_0041ab4a;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar1 = param_1[9];
  FUN_004085f0(param_2,(int *)&puStack_c);
  FUN_0040bb5c(puStack_c,(int *)&puStack_8);
  FUN_00403e78(puStack_8,(uint *)&DAT_0041ab60);
  if ((bool)uVar2) {
    *(undefined1 *)(param_1 + 9) = 0;
  }
  FUN_00419764(param_1,param_2);
  *(char *)(param_1 + 9) = (char)iVar1;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0041ab51;
  puStack_20 = (undefined1 *)0x41ab49;
  FUN_00403b0c((int *)&puStack_c,2);
  return;
}

