/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00470a30 reviewed_launcher_00470a30
 * Signature and identifiers may be inferred. Body: 00470a30-00470ab8
 * Decompiler message: 
 */

void reviewed_launcher_00470a30(char *param_1,int *param_2)

{
  int iVar1;
  byte *pbVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined *puStack_c;
  char *pcStack_8;
  
  puStack_c = (undefined *)0x0;
  puStack_18 = (undefined1 *)0x470a4a;
  pcStack_8 = param_1;
  FUN_00403f1c((int)param_1);
  puStack_1c = &LAB_00470ab9;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = &stack0xfffffffc;
  iVar1 = FUN_00404054(".",pcStack_8);
  if (iVar1 < 1) {
    FUN_00403ae8(param_2);
  }
  else {
    FUN_00403f70((int)pcStack_8,1,iVar1 - 1,(int *)&puStack_c);
    pbVar2 = FUN_00403f2c(puStack_c);
    pbVar2 = FUN_004088ec(pbVar2);
    FUN_00403ca0(param_2,(char *)pbVar2);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00470ac0;
  puStack_1c = (undefined1 *)0x470ab8;
  FUN_00403b0c((int *)&puStack_c,2);
  return;
}

