/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046cf18 reviewed_launcher_0046cf18
 * Signature and identifiers may be inferred. Body: 0046cf18-0046d08b
 * Decompiler message: 
 */

void reviewed_launcher_0046cf18(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  int iVar2;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStackY_34;
  undefined1 *puStackY_30;
  undefined1 *puStackY_2c;
  undefined4 in_stack_ffffffd8;
  undefined4 in_stack_ffffffdc;
  undefined *puStack_10;
  byte *pbStack_c;
  uint *puStack_8;
  
  puStack_8 = (uint *)0x0;
  pbStack_c = (byte *)0x0;
  puStack_10 = (undefined *)0x0;
  if (param_2 != '\0') {
    puStackY_2c = (undefined1 *)0x46cf2f;
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffd8,in_stack_ffffffdc);
    param_3 = extraout_ECX;
  }
  puStackY_30 = &LAB_0046d08c;
  uStackY_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_34;
  puStackY_2c = &stack0xfffffffc;
  FUN_0044c77c(param_1,'\0',param_3);
  piVar1 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX_00);
  param_1[0x50] = (int)piVar1;
  piVar1 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX_01);
  param_1[0x51] = (int)piVar1;
  piVar1 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX_02);
  param_1[0x52] = (int)piVar1;
  piVar1 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX_03);
  param_1[0x53] = (int)piVar1;
  piVar1 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX_04);
  param_1[0x54] = (int)piVar1;
  piVar1 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX_05);
  param_1[0x55] = (int)piVar1;
  FUN_0042b8d4(param_1,CONCAT31((int3)((uint)extraout_EDX >> 8),5),extraout_ECX_06);
  param_1[0x58] = 0xffffff;
  param_1[0x59] = 0;
  uVar3 = 1;
  param_1[0x57] = 0;
  *(undefined1 *)(param_1 + 0x56) = 1;
  *(undefined1 *)(param_1 + 0x5e) = 1;
  *(undefined1 *)((int)param_1 + 0x179) = 1;
  iVar2 = FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',extraout_ECX_07);
  param_1[0x6a] = iVar2;
  iVar2 = FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',extraout_ECX_08);
  param_1[0x6b] = iVar2;
  param_1[0x71] = DAT_0047c548;
  FUN_0042c400((int)param_1,'\x01');
  FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&puStack_10);
  FUN_004085b8(puStack_10,(int *)&pbStack_c);
  FUN_00407ea4(pbStack_c,(int *)&puStack_8);
  FUN_00403e78(puStack_8,(uint *)"DELPHI32.EXE");
  if (!(bool)uVar3) {
    iVar2 = *(int *)PTR_DAT_0047cc8c;
    *(int **)(iVar2 + 0x10c) = param_1;
    *(undefined1 **)(iVar2 + 0x108) = &LAB_004708a8;
  }
  *in_FS_OFFSET = uStackY_34;
  puStackY_2c = &LAB_0046d093;
  puStackY_30 = (undefined1 *)0x46d08b;
  FUN_00403b0c((int *)&puStack_10,3);
  return;
}

