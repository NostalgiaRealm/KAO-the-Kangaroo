/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457090 reviewed_launcher_00457090
 * Signature and identifiers may be inferred. Body: 00457090-004571ab
 * Decompiler message: 
 */

void reviewed_launcher_00457090(int *param_1,int *param_2)

{
  byte bVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined *puStack_c;
  undefined *puStack_8;
  
  puStack_1c = &stack0xfffffffc;
  puStack_8 = (undefined *)0x0;
  puStack_c = (undefined *)0x0;
  puStack_20 = &LAB_004571ac;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uVar3 = FUN_00402fbc(param_2,(int)&PTR_FUN_004157e8);
  if ((char)uVar3 == '\0') {
    uVar3 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_004571bc_00453498);
    if ((char)uVar3 == '\0') {
      FUN_0040fe70(param_1,param_2);
    }
    else {
      uVar5 = FUN_00456e28((int)param_2);
      FUN_00456e48((int)param_1,uVar5);
      FUN_00456e90((int)param_2,(int *)&puStack_c);
      FUN_00456eb4((int)param_1,puStack_c);
      uVar2 = FUN_00456de4((int)param_2);
      FUN_00456df8((int)param_1,uVar2);
      bVar1 = FUN_00456f24((int)param_2);
      FUN_00456f74((int)param_1,bVar1);
      uVar3 = FUN_00457020((int)param_2);
      FUN_00457050((int)param_1,(char)uVar3);
    }
  }
  else {
    FUN_00456e48((int)param_1,param_2[6]);
    FUN_004170b8((int)param_2,(int *)&puStack_8);
    FUN_00456eb4((int)param_1,puStack_8);
    uVar3 = FUN_004171d0((int)param_2);
    FUN_00456df8((int)param_1,(char)uVar3);
    bVar1 = FUN_00417168((int)param_2);
    FUN_00456f74((int)param_1,bVar1);
    iVar4 = FUN_0041712c((int)param_2);
    FUN_00456fe8((int)param_1,iVar4);
    uVar3 = FUN_004171a0((int)param_2);
    FUN_00457050((int)param_1,(char)uVar3);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_004571b3;
  puStack_20 = (undefined1 *)0x4571ab;
  FUN_00403b0c((int *)&puStack_c,2);
  return;
}

