/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043097c FUN_0043097c
 * Signature and identifiers may be inferred. Body: 0043097c-00430a5a
 * Decompiler message: 
 */

void FUN_0043097c(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int *piVar3;
  HKL hkl;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined *local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_8 = (undefined *)0x0;
  puStack_1c = &LAB_00430a5b;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (PTR_DAT_0047cde8[8] != '\0') {
    puVar1 = &stack0xfffffffc;
    if (param_1[0x56] != 0) {
      FUN_004485d8(*(int *)PTR_DAT_0047cdc4,(int *)&local_8,param_3);
      iVar2 = FUN_00407fe4((undefined *)param_1[0x56],local_8);
      puVar1 = puStack_18;
      if (iVar2 != 0) {
        piVar3 = (int *)FUN_004483d8(*(int *)PTR_DAT_0047cdc4,extraout_EDX,extraout_ECX);
        iVar2 = (**(code **)(*piVar3 + 0x14))();
        puVar1 = puStack_18;
        if (iVar2 != 0) {
          hkl = *(HKL *)(*(int *)PTR_DAT_0047cdc4 + 0x30);
          if ((char)param_1[0x55] != '\0') {
            piVar3 = (int *)FUN_004483d8(*(int *)PTR_DAT_0047cdc4,extraout_EDX_00,extraout_ECX_00);
            iVar2 = (**(code **)(*piVar3 + 0x50))(piVar3,param_1[0x56]);
            if (-1 < iVar2) {
              piVar3 = (int *)FUN_004483d8(*(int *)PTR_DAT_0047cdc4,extraout_EDX_01,extraout_ECX_01)
              ;
              hkl = (HKL)(**(code **)(*piVar3 + 0x18))(piVar3,iVar2);
            }
          }
          ActivateKeyboardLayout(hkl,1);
          puVar1 = puStack_18;
        }
      }
    }
    puStack_18 = puVar1;
    iVar2 = FUN_00432394(param_1);
    FUN_00436884(iVar2,(char)param_1[0x55]);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00430a62;
  puStack_1c = (undefined1 *)0x430a5a;
  FUN_00403ae8((int *)&local_8);
  return;
}

