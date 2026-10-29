/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040a004 FUN_0040a004
 * Signature and identifiers may be inferred. Body: 0040a004-0040a07c
 * Decompiler message: 
 */

void FUN_0040a004(int param_1,int *param_2,undefined *param_3)

{
  uint uVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined **ppuVar3;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined *local_c;
  int local_8;
  
  puStack_1c = &stack0xfffffffc;
  local_c = (undefined *)0x0;
  puStack_20 = &LAB_0040a07d;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = param_1;
  if (param_3 != (undefined *)0x0) {
    FUN_00409f4c(param_1,param_2);
    ppuVar3 = &local_c;
    uVar1 = FUN_00403d68((int)param_3);
    FUN_00403f70(local_8,*param_2,uVar1,(int *)ppuVar3);
    iVar2 = FUN_00407fe4(param_3,local_c);
    if (iVar2 == 0) {
      iVar2 = FUN_00403d68((int)param_3);
      *param_2 = *param_2 + iVar2;
    }
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0040a084;
  puStack_20 = (undefined1 *)0x40a07c;
  FUN_00403ae8((int *)&local_c);
  return;
}

