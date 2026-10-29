/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0047098c FUN_0047098c
 * Signature and identifiers may be inferred. Body: 0047098c-00470a14
 * Decompiler message: 
 */

void FUN_0047098c(char *param_1,int *param_2)

{
  int iVar1;
  byte *pbVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined *local_c;
  char *local_8;
  
  local_c = (undefined *)0x0;
  puStack_18 = (undefined1 *)0x4709a6;
  local_8 = param_1;
  FUN_00403f1c((int)param_1);
  puStack_1c = &LAB_00470a15;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = &stack0xfffffffc;
  iVar1 = FUN_00404054(".",local_8);
  if (iVar1 < 1) {
    FUN_00403ae8(param_2);
  }
  else {
    FUN_00403f70((int)local_8,iVar1 + 1,3,(int *)&local_c);
    pbVar2 = FUN_00403f2c(local_c);
    pbVar2 = FUN_004088ec(pbVar2);
    FUN_00403ca0(param_2,(char *)pbVar2);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00470a1c;
  puStack_1c = (undefined1 *)0x470a14;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

