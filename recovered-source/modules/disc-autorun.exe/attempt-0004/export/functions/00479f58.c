/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00479f58 FUN_00479f58
 * Signature and identifiers may be inferred. Body: 00479f58-0047a084
 * Decompiler message: 
 */

void FUN_00479f58(byte *param_1,int *param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  undefined *puVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  byte **ppbVar7;
  int *piVar8;
  uint *puVar9;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  uint *local_18;
  uint *local_14;
  int local_10;
  byte *local_c;
  byte *local_8;
  
  local_c = (byte *)0x0;
  local_10 = 0;
  local_14 = (uint *)0x0;
  local_18 = (uint *)0x0;
  puStack_28 = (undefined1 *)0x479f72;
  local_8 = param_1;
  FUN_00403f1c((int)param_1);
  piVar4 = (int *)(param_4 + -4);
  puVar5 = (undefined *)(param_4 + -0x1d4);
  puStack_2c = &LAB_0047a085;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = &stack0xfffffffc;
  FUN_00403ae8(param_2);
  uVar2 = FUN_004084b4(*(undefined **)(param_4 + -8));
  if ((char)uVar2 != '\0') {
    FUN_00405830(puVar5);
    FUN_00405a0f(puVar5);
    FUN_004027d4();
    do {
      FUN_0040586c(puVar5);
      cVar1 = FUN_004027d4();
      if (cVar1 != '\0') goto LAB_0047a06a;
      FUN_00404128(puVar5,piVar4);
      FUN_004059ac(puVar5);
      FUN_004027d4();
      ppbVar7 = &local_c;
      iVar3 = FUN_00404054("=",(char *)*piVar4);
      FUN_00403f70(*piVar4,0,iVar3 - 1,(int *)ppbVar7);
      FUN_00408078((int)local_c,&local_10);
      FUN_00403b80((int *)&local_c,local_10);
      piVar8 = piVar4;
      iVar3 = FUN_00404054(" = ",(char *)*piVar4);
      uVar6 = iVar3 + 2 == 0;
      FUN_00403f70(*piVar4,iVar3 + 2,0x1e,piVar8);
      FUN_00407ea4(local_c,(int *)&local_14);
      puVar9 = local_14;
      FUN_00407ea4(local_8,(int *)&local_18);
      FUN_00403e78(puVar9,local_18);
    } while (!(bool)uVar6);
    FUN_00408078(*piVar4,param_2);
  }
LAB_0047a06a:
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0047a08c;
  puStack_2c = (undefined1 *)0x47a084;
  FUN_00403b0c((int *)&local_18,5);
  return;
}

