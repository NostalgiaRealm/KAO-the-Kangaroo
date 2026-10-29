/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00479750 reviewed_launcher_00479750
 * Signature and identifiers may be inferred. Body: 00479750-00479790;00479802-00479852
 * Decompiler message: 
 */

void reviewed_launcher_00479750(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 uVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined *puStack_14;
  undefined1 *puStack_10;
  uint *puStack_8;
  
  puStack_10 = &stack0xfffffffc;
  puStack_8 = (uint *)0x0;
  puStack_14 = &UNK_00479853;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  FUN_004472d8(*(int **)PTR_DAT_0047cb9c,param_2,param_3);
  (**(code **)(**(int **)PTR_DAT_0047cb9c + 0x80))();
  uVar1 = FUN_00425ad8((int *)param_1[0xeb]);
  uVar2 = extraout_ECX;
  uVar3 = extraout_EDX;
  switch(uVar1) {
  case 0:
    FUN_004798c8(param_1,(undefined4 *)&DAT_00479868);
    uVar2 = extraout_ECX_00;
    uVar3 = extraout_EDX_00;
    break;
  case 1:
    FUN_004798c8(param_1,(undefined4 *)&DAT_00479874);
    uVar2 = extraout_ECX_01;
    uVar3 = extraout_EDX_01;
    break;
  case 2:
    FUN_004798c8(param_1,(undefined4 *)&DAT_00479880);
    uVar2 = extraout_ECX_02;
    uVar3 = extraout_EDX_02;
    break;
  case 3:
    FUN_004798c8(param_1,(undefined4 *)&DAT_0047988c);
    uVar2 = extraout_ECX_03;
    uVar3 = extraout_EDX_03;
    break;
  case 4:
    FUN_004798c8(param_1,(undefined4 *)&DAT_00479898);
    uVar2 = extraout_ECX_04;
    uVar3 = extraout_EDX_04;
    break;
  case 5:
    FUN_004798c8(param_1,(undefined4 *)&DAT_004798a4);
    uVar2 = extraout_ECX_05;
    uVar3 = extraout_EDX_05;
  }
  FUN_004472d0(*(int **)PTR_DAT_0047cb9c,uVar3,uVar2);
  FUN_00459094(0x4798b0,&puStack_8);
  FUN_00403d70((int *)&puStack_8,(undefined4 *)&DAT_004798c0);
  FUN_0042c2ec(*(int *)(*(int *)PTR_DAT_0047cb9c + 0x2d0),puStack_8);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0047985a;
  puStack_14 = (undefined *)0x479852;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

