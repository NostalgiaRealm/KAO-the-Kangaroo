/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00434344 FUN_00434344
 * Signature and identifiers may be inferred. Body: 00434344-0043444f
 * Decompiler message: 
 */

void FUN_00434344(int *param_1,char param_2,int param_3)

{
  undefined1 uVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  int extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar6;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 in_stack_ffffffd4;
  undefined4 in_stack_ffffffd8;
  
  if (param_2 != '\0') {
    puStack_30 = (undefined1 *)0x434359;
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffd4,in_stack_ffffffd8);
    param_3 = extraout_ECX;
  }
  puStack_30 = (undefined1 *)0x43436c;
  FUN_00402e14(param_1,'\0',param_3);
  param_1[3] = 4;
  param_1[5] = param_3;
  param_1[0x1c] = 0x40000;
  param_1[6] = 0xc;
  if ((*(char *)(param_3 + 0x4b) == '\x01') || (*(char *)(param_3 + 0x4b) == '\x02')) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  *(undefined1 *)(param_1 + 7) = uVar1;
  puStack_30 = (undefined1 *)0x4343bc;
  iVar2 = FUN_00433e98((int *)&LAB_00429230,'\x01',(int)param_1);
  param_1[0x19] = iVar2;
  puStack_30 = (undefined1 *)0x4343ce;
  piVar3 = FUN_004174cc((int *)&PTR_FUN_00415a64,'\x01',extraout_ECX_00);
  param_1[4] = (int)piVar3;
  puStack_30 = (undefined1 *)0x4343e2;
  uVar4 = FUN_0041e1c4(0,0xffffff);
  puStack_30 = (undefined1 *)0x4343eb;
  FUN_0041764c(piVar3,uVar4);
  puStack_30 = (undefined1 *)0x4343f3;
  FUN_0043450c((int)param_1);
  puStack_34 = &LAB_00434450;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = &stack0xfffffffc;
  iVar2 = FUN_0042f2fc(param_3);
  if (-1 < iVar2 + -1) {
    iVar5 = 0;
    do {
      uVar6 = 0;
      uVar4 = FUN_0042f2c0(param_3,iVar5);
      (**(code **)(*param_1 + 8))(param_1,uVar4,3,uVar6);
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  FUN_00434074(param_1[0x19]);
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_00434457;
  puStack_34 = (undefined1 *)0x43444f;
  FUN_00434510((int)param_1);
  return;
}

