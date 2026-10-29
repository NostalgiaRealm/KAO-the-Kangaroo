/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004706ac FUN_004706ac
 * Signature and identifiers may be inferred. Body: 004706ac-00470895
 * Decompiler message: 
 */

void FUN_004706ac(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  int *piVar7;
  undefined4 uStack_6c;
  undefined1 *puStack_68;
  undefined1 *puStack_64;
  char *local_54;
  char *local_50;
  char *local_4c;
  char *local_48;
  char *local_44;
  char *local_40;
  int local_3c [4];
  int local_2c [4];
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  puStack_64 = &stack0xfffffffc;
  local_54 = (char *)0x0;
  local_50 = (char *)0x0;
  local_4c = (char *)0x0;
  local_48 = (char *)0x0;
  local_44 = (char *)0x0;
  local_40 = (char *)0x0;
  puStack_68 = &LAB_00470896;
  uStack_6c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_6c;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  iVar1 = FUN_00403d68(param_4);
  iVar2 = (**(code **)(**(int **)(local_8 + 0x154) + 0x2c))();
  iVar3 = FUN_00403d68((int)PTR_s_ABCDEFGHIJKLMNOPQRSTUVWXYZ_____0047c53c);
  iVar2 = iVar2 / iVar3;
  local_18 = (**(code **)(**(int **)(local_8 + 0x154) + 0x20))();
  local_18 = local_18 / 3;
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    local_1c = iVar1;
    do {
      uVar6 = CONCAT31((int3)((uint)iVar1 >> 8),*(undefined1 *)(param_4 + iVar3));
      FUN_00403c90((int *)&local_40,uVar6);
      iVar1 = FUN_00404054(local_40,PTR_s_ABCDEFGHIJKLMNOPQRSTUVWXYZ_____0047c53c);
      if (iVar1 == 0) {
        FUN_00403c90((int *)&local_48,uVar6);
        iVar1 = FUN_00404054(local_48,PTR_s_0123456789___<>________________0047c540);
        if (iVar1 == 0) {
          FUN_00403c90((int *)&local_50,uVar6);
          iVar1 = FUN_00404054(local_50,PTR_s_abcdefghijklmnopqrstuvwxyz_0047c544);
          if (iVar1 == 0) {
            local_14 = 1;
            iVar1 = 10;
          }
          else {
            local_14 = 2;
            FUN_00403c90((int *)&local_54,uVar6);
            iVar1 = FUN_00404054(local_54,PTR_s_abcdefghijklmnopqrstuvwxyz_0047c544);
            iVar1 = iVar1 + -1;
          }
        }
        else {
          local_14 = 1;
          FUN_00403c90((int *)&local_4c,uVar6);
          iVar1 = FUN_00404054(local_4c,PTR_s_0123456789___<>________________0047c540);
          iVar1 = iVar1 + -1;
        }
      }
      else {
        local_14 = 0;
        FUN_00403c90((int *)&local_44,uVar6);
        iVar1 = FUN_00404054(local_44,PTR_s_ABCDEFGHIJKLMNOPQRSTUVWXYZ_____0047c53c);
        iVar1 = iVar1 + -1;
      }
      FUN_0040ede8(iVar1 * iVar2,local_14 * local_18,(iVar1 + 1) * iVar2,local_3c,
                   (local_14 + 1) * local_18);
      FUN_0040ede8(iVar3 * iVar2 + local_c,local_10,(iVar3 + 1) * iVar2 + local_c,local_2c,
                   local_10 + local_18);
      piVar7 = local_3c;
      piVar4 = (int *)FUN_0041c4a0(*(int **)(local_8 + 0x154));
      piVar5 = (int *)FUN_0044cac0(local_8,extraout_EDX,extraout_ECX);
      FUN_004178e8(piVar5,local_2c,piVar4,piVar7);
      iVar3 = iVar3 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  *in_FS_OFFSET = uStack_6c;
  puStack_64 = &LAB_0047089d;
  puStack_68 = (undefined1 *)0x470895;
  FUN_00403b0c((int *)&local_54,6);
  return;
}

