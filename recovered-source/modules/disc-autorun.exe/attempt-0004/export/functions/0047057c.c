/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0047057c FUN_0047057c
 * Signature and identifiers may be inferred. Body: 0047057c-00470699
 * Decompiler message: 
 */

void FUN_0047057c(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 uVar6;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  int *piVar7;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  char *local_40;
  int local_3c [4];
  int local_2c [4];
  int local_1c;
  int local_18;
  undefined1 local_11;
  int local_10;
  int local_c;
  int local_8;
  
  puStack_50 = &stack0xfffffffc;
  local_40 = (char *)0x0;
  puStack_54 = &LAB_0047069a;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  iVar1 = FUN_00403d68(param_4);
  iVar2 = (**(code **)(**(int **)(local_8 + 0x150) + 0x2c))();
  iVar3 = FUN_00403d68((int)PTR_s_0123456789_0047c538);
  iVar2 = iVar2 / iVar3;
  local_18 = (**(code **)(**(int **)(local_8 + 0x150) + 0x20))();
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    uVar6 = extraout_EDX;
    local_1c = iVar1;
    do {
      local_11 = *(undefined1 *)(param_4 + iVar3);
      FUN_00403c90((int *)&local_40,CONCAT31((int3)((uint)uVar6 >> 8),local_11));
      iVar1 = FUN_00404054(local_40,PTR_s_0123456789_0047c538);
      if (iVar1 == 0) {
        iVar1 = 0;
      }
      else {
        iVar1 = iVar1 + -1;
      }
      FUN_0040ede8(iVar1 * iVar2,0,(iVar1 + 1) * iVar2,local_3c,local_18);
      FUN_0040ede8(iVar3 * iVar2 + local_c,local_10,(iVar3 + 1) * iVar2 + local_c,local_2c,
                   local_10 + local_18);
      piVar7 = local_3c;
      piVar4 = (int *)FUN_0041c4a0(*(int **)(local_8 + 0x150));
      piVar5 = (int *)FUN_0044cac0(local_8,extraout_EDX_00,extraout_ECX);
      FUN_004178e8(piVar5,local_2c,piVar4,piVar7);
      iVar3 = iVar3 + 1;
      local_1c = local_1c + -1;
      uVar6 = extraout_EDX_01;
    } while (local_1c != 0);
  }
  *in_FS_OFFSET = uStack_58;
  puStack_50 = &LAB_004706a1;
  puStack_54 = (undefined1 *)0x470699;
  FUN_00403ae8((int *)&local_40);
  return;
}

