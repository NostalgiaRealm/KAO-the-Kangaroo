/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00470fc0 FUN_00470fc0
 * Signature and identifiers may be inferred. Body: 00470fc0-004710b8
 * Decompiler message: 
 */

void FUN_00470fc0(int *param_1,undefined *param_2,byte param_3)

{
  byte *pbVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int local_14;
  byte *local_10;
  byte local_9;
  int *local_8;
  
  puStack_24 = &stack0xfffffffc;
  local_14 = 0;
  puStack_28 = &LAB_004710d6;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_30 = (undefined1 *)0x470ff2;
  local_9 = param_3;
  local_8 = param_1;
  FUN_00410228(param_1);
  puStack_34 = &LAB_004710b9;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = &stack0xfffffffc;
  (**(code **)(*local_8 + 0x40))();
  for (local_10 = FUN_00403f2c(param_2); (byte)(*local_10 - 1) < 0x20;
      local_10 = (byte *)CharNextA((LPCSTR)local_10)) {
  }
  while (pbVar1 = local_10, *local_10 != 0) {
    if (*local_10 == 0x22) {
      FUN_004080c8((int *)&local_10,'\"',&local_14);
    }
    else {
      for (; (0x1f < *local_10 && (param_3 != *local_10));
          local_10 = (byte *)CharNextA((LPCSTR)local_10)) {
      }
      FUN_00403bd0(&local_14,(undefined4 *)pbVar1,(int)local_10 - (int)pbVar1);
    }
    (**(code **)(*local_8 + 0x34))(local_8,local_14);
    for (; (byte)(*local_10 - 1) < 0x20; local_10 = (byte *)CharNextA((LPCSTR)local_10)) {
    }
    if (param_3 == *local_10) {
      do {
        local_10 = (byte *)CharNextA((LPCSTR)local_10);
      } while ((byte)(*local_10 - 1) < 0x20);
    }
  }
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_004710c0;
  puStack_34 = (undefined1 *)0x4710b8;
  FUN_004102e4(local_8);
  return;
}

