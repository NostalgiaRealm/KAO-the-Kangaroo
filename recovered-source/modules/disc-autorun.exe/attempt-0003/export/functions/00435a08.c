/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00435a08 reviewed_launcher_00435a08
 * Signature and identifiers may be inferred. Body: 00435a08-00435aef
 * Decompiler message: 
 */

void reviewed_launcher_00435a08(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar4;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int iStack_18;
  int *piStack_14;
  int iStack_10;
  int iStack_c;
  int *piStack_8;
  
  puStack_28 = &stack0xfffffffc;
  iStack_18 = 0;
  puStack_2c = &LAB_00435b41;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined1 *)0x435a3d;
  iStack_c = param_1;
  piStack_8 = param_2;
  (**(code **)(*param_2 + 8))(param_2,param_1 + 0x70,4);
  puStack_34 = (undefined1 *)0x435a49;
  piStack_14 = (int *)FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',extraout_ECX);
  puStack_38 = &LAB_00435af0;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_34 = &stack0xfffffffc;
  iVar1 = FUN_00430c8c(*(int *)(iStack_c + 0x14));
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    do {
      iVar2 = FUN_00430ca0(*(int *)(iStack_c + 0x14),iVar3);
      if ((*(char *)(iVar2 + 0x47) == '\0') && (*(int *)(iVar2 + 8) != 0)) {
        (**(code **)(*piStack_14 + 0x34))(piStack_14,*(undefined4 *)(iVar2 + 8));
      }
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  iStack_10 = (**(code **)(*piStack_14 + 0x14))();
  (**(code **)(*piStack_8 + 8))(piStack_8,&iStack_10,4);
  if (-1 < iStack_10 + -1) {
    iVar3 = 0;
    iVar1 = iStack_10;
    do {
      puVar4 = &stack0xfffffffc;
      (**(code **)(*piStack_14 + 0xc))(piStack_14,iVar3,&iStack_18);
      FUN_004358d4(iStack_18,extraout_EDX,extraout_ECX_00,(int)puVar4);
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00435af7;
  puStack_38 = (undefined1 *)0x435aef;
  FUN_00402e44(piStack_14);
  return;
}

