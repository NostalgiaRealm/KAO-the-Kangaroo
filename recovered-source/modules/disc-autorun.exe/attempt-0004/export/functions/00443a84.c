/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00443a84 reviewed_launcher_00443a84
 * Signature and identifiers may be inferred. Body: 00443a84-00443c83
 * Decompiler message: 
 */

void reviewed_launcher_00443a84(int *param_1,int *param_2)

{
  int *piVar1;
  bool bVar2;
  int nNumber;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x443a97;
  FUN_0042ee64((int)param_1);
  puStack_18 = &LAB_00443c84;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  param_1[0x94] = 0;
  param_1[0x95] = 0;
  param_1[0x96] = 0;
  bVar2 = false;
  *(byte *)(param_1 + 0x87) = DAT_0047d4cd ^ 1;
  puStack_14 = &stack0xfffffffc;
  FUN_0042e6c4(param_1,param_2);
  if ((param_1[0x91] != 0) && (0 < param_1[0x96])) {
    if (((*(byte *)(param_1 + 0x22) & 0x10) != 0) &&
       (param_1[0x91] != *(int *)(DAT_0047d7d4 + 0x34))) {
      iVar3 = param_1[0x91];
      iVar4 = *(int *)(DAT_0047d7d4 + 0x34);
      piVar1 = (int *)param_1[0x16];
      nNumber = FUN_00417088((int)piVar1);
      iVar3 = MulDiv(nNumber,iVar4,iVar3);
      FUN_00417090(piVar1,iVar3);
    }
    param_1[0x91] = *(int *)(DAT_0047d7d4 + 0x34);
    iVar3 = FUN_00443db4((int)param_1);
    if (iVar3 != param_1[0x96]) {
      bVar2 = true;
      FUN_0044300c((int)param_1,iVar3,param_1[0x96]);
      FUN_00431ee4((int)param_1,iVar3,param_1[0x96]);
      if ((*(byte *)(param_1 + 0x22) & 4) != 0) {
        iVar4 = MulDiv(param_1[0x94],iVar3,param_1[0x96]);
        param_1[0x94] = iVar4;
      }
      if ((*(byte *)(param_1 + 0x22) & 8) != 0) {
        iVar3 = MulDiv(param_1[0x95],iVar3,param_1[0x96]);
        param_1[0x95] = iVar3;
      }
    }
  }
  if (0 < param_1[0x94]) {
    FUN_0042bd38(param_1,param_1[0x94]);
  }
  if (0 < param_1[0x95]) {
    FUN_0042bd7c(param_1,param_1[0x95]);
  }
  *(undefined1 *)(param_1 + 0x22) = 0;
  if (!bVar2) {
    FUN_0044300c((int)param_1,1,1);
    FUN_00431ee4((int)param_1,1,1);
  }
  FUN_0042d260((int)param_1,0xb03d,0,0);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00443c8b;
  puStack_18 = (undefined1 *)0x443c83;
  FUN_0042ee6c(param_1);
  return;
}

