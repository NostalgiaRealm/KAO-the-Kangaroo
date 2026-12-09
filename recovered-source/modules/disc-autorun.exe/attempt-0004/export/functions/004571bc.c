/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004571bc reviewed_launcher_004571bc
 * Signature and identifiers may be inferred. Body: 004571bc-004572dd
 * Decompiler message: 
 */

void reviewed_launcher_004571bc(int *param_1,int *param_2)

{
  undefined1 uVar1;
  byte bVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined *puStack_c;
  undefined4 *puStack_8;
  
  puStack_1c = &stack0xfffffffc;
  puStack_8 = (undefined4 *)0x0;
  puStack_c = (undefined *)0x0;
  puStack_20 = &LAB_004572de;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uVar3 = FUN_00402fbc(param_2,(int)&PTR_FUN_004157e8);
  if ((char)uVar3 == '\0') {
    uVar3 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_004571bc_00453498);
    if ((char)uVar3 == '\0') {
      FUN_0040ff54(param_1,param_2);
    }
    else {
      uVar5 = FUN_00456e28((int)param_1);
      FUN_00456e48((int)param_2,uVar5);
      FUN_00456e90((int)param_1,(int *)&puStack_c);
      FUN_00456eb4((int)param_2,puStack_c);
      uVar1 = FUN_00456de4((int)param_1);
      FUN_00456df8((int)param_2,uVar1);
      bVar2 = FUN_00456f24((int)param_1);
      FUN_00456f74((int)param_2,bVar2);
      uVar3 = FUN_00457020((int)param_1);
      FUN_00457050((int)param_2,(char)uVar3);
    }
  }
  else {
    iVar4 = FUN_00456e28((int)param_1);
    FUN_00416ea8(param_2,iVar4,extraout_ECX);
    FUN_00456e90((int)param_1,(int *)&puStack_8);
    FUN_004170d0(param_2,puStack_8);
    uVar1 = FUN_00456de4((int)param_1);
    FUN_004171d8(param_2,uVar1);
    bVar2 = FUN_00456f24((int)param_1);
    FUN_00417174(param_2,bVar2);
    iVar4 = FUN_00456fcc((int)param_1);
    FUN_00417148(param_2,iVar4);
    uVar3 = FUN_00457020((int)param_1);
    FUN_004171a8(param_2,(char)uVar3);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_004572e5;
  puStack_20 = (undefined1 *)0x4572dd;
  FUN_00403b0c((int *)&puStack_c,2);
  return;
}

