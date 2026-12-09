/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041fa20 FUN_0041fa20
 * Signature and identifiers may be inferred. Body: 0041fa20-0041fbfa;0041fc2e-0041fc4e
 * Decompiler message: 
 */

void FUN_0041fa20(int param_1,undefined4 param_2,undefined4 param_3)

{
  LPBYTE pBVar1;
  undefined4 uVar2;
  BOOL BVar3;
  int *piVar4;
  char *pcVar5;
  int *piVar6;
  byte bVar7;
  DWORD Flags;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_60;
  undefined1 *puStack_5c;
  undefined1 *puStack_58;
  undefined4 local_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 local_3c;
  undefined1 local_38;
  char *local_34;
  undefined1 local_30;
  byte *local_2c;
  int local_28;
  int local_24;
  DWORD local_20;
  DWORD local_1c;
  DWORD local_18;
  LPBYTE local_14;
  LPBYTE local_10;
  int local_c;
  int local_8;
  
  puStack_4c = &stack0xfffffffc;
  local_28 = 0;
  local_2c = (byte *)0x0;
  local_24 = 0;
  puStack_50 = &LAB_0041fc4f;
  local_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_54;
  local_8 = param_1;
  if (*(int *)(param_1 + 0x10) == 0) {
    puStack_58 = (undefined1 *)0x41fa5e;
    uVar2 = FUN_00402e14((int *)&PTR_FUN_0040e4e8,'\x01',param_3);
    *(undefined4 *)(local_8 + 0x10) = uVar2;
    puStack_5c = &LAB_0041fc0c;
    uStack_60 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_60;
    if (*(int *)PTR_DAT_0047cde0 == 2) {
      Flags = 6;
      bVar7 = 4;
    }
    else {
      Flags = 2;
      bVar7 = 5;
    }
    local_18 = 0;
    puStack_58 = &stack0xfffffffc;
    EnumPrintersA(Flags,(LPSTR)0x0,(uint)bVar7,(LPBYTE)0x0,0,&local_18,&local_1c);
    if (local_18 == 0) {
      *in_FS_OFFSET = uStack_60;
    }
    else {
      local_10 = (LPBYTE)FUN_00402704(local_18);
      uVar2 = *in_FS_OFFSET;
      *in_FS_OFFSET = &stack0xffffff94;
      BVar3 = EnumPrintersA(Flags,(LPSTR)0x0,(uint)bVar7,local_10,local_18,&local_18,&local_1c);
      if (BVar3 != 0) {
        local_14 = local_10;
        if (-1 < (int)(local_1c - 1)) {
          local_20 = local_1c;
          do {
            pBVar1 = local_14;
            if (bVar7 == 4) {
              pcVar5 = *(char **)local_14;
              piVar4 = FUN_0041f13c((int *)&DAT_0041f108,'\x01',(char *)0x0,(char *)0x0,pcVar5);
              FUN_00403ca0(&local_24,pcVar5);
              (**(code **)(**(int **)(local_8 + 0x10) + 0x38))
                        (*(int **)(local_8 + 0x10),local_24,piVar4);
              local_14 = local_14 + 0xc;
            }
            else {
              local_c = *(int *)(local_14 + 4);
              pcVar5 = FUN_0041f04c(&local_c);
              while (*pcVar5 != '\0') {
                piVar6 = FUN_0041f13c((int *)&DAT_0041f108,'\x01',(char *)0x0,pcVar5,
                                      *(char **)pBVar1);
                piVar4 = &local_28;
                FUN_0040545c((undefined4 *)PTR_PTR_0047ca78,(int *)&local_2c);
                local_3c = *(undefined4 *)pBVar1;
                local_38 = 6;
                local_30 = 6;
                local_34 = pcVar5;
                FUN_00408e40(local_2c,&local_3c,1,piVar4);
                (**(code **)(**(int **)(local_8 + 0x10) + 0x38))
                          (*(int **)(local_8 + 0x10),local_28,piVar6);
                pcVar5 = FUN_0041f04c(&local_c);
              }
              local_14 = local_14 + 0x14;
            }
            local_20 = local_20 - 1;
          } while (local_20 != 0);
        }
        *in_FS_OFFSET = uVar2;
        FUN_0040271c((int)local_10);
        return;
      }
      FUN_0040363c();
      *in_FS_OFFSET = uStack_60;
    }
  }
  *in_FS_OFFSET = local_54;
  puStack_4c = &LAB_0041fc56;
  puStack_50 = (undefined1 *)0x41fc4e;
  FUN_00403b0c((int *)&local_2c,3);
  return;
}

