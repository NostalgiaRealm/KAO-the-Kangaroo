/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456eb4 FUN_00456eb4
 * Signature and identifiers may be inferred. Body: 00456eb4-00456f16
 * Decompiler message: 
 */

void FUN_00456eb4(int param_1,undefined *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 local_44;
  undefined4 local_40;
  char local_2a [34];
  undefined *local_8;
  
  puStack_4c = (undefined1 *)0x456ec8;
  local_8 = param_2;
  FUN_00403f1c((int)param_2);
  puStack_50 = &LAB_00456f17;
  uStack_54 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_54;
  puStack_4c = &stack0xfffffffc;
  FUN_00456d4c(param_1,&local_44);
  local_40 = 0x20000000;
  FUN_004087ac(local_2a,local_8,0x20);
  FUN_00456da8(param_1,(LPARAM)&local_44);
  *in_FS_OFFSET = uStack_54;
  puStack_4c = &LAB_00456f1e;
  puStack_50 = (undefined1 *)0x456f16;
  FUN_00403ae8((int *)&local_8);
  return;
}

