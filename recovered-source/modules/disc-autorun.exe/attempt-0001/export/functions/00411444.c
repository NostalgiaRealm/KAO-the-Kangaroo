/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00411444 FUN_00411444
 * Signature and identifiers may be inferred. Body: 00411444-004114e6
 * Decompiler message: 
 */

void FUN_00411444(int *param_1,int *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_14;
  
  if (param_3 == 0) {
    puStack_28 = (undefined1 *)0x411463;
    FUN_00411390(param_2,0);
    puStack_28 = (undefined1 *)0x41146b;
    param_3 = FUN_0041139c(param_2);
  }
  local_14 = param_3;
  if (0xf000 < param_3) {
    local_14 = 0xf000;
  }
  puStack_28 = (undefined1 *)0x41148c;
  iVar1 = FUN_00402704(local_14);
  puStack_2c = &LAB_004114e7;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = &stack0xfffffffc;
  for (; param_3 != 0; param_3 = param_3 - iVar2) {
    iVar2 = param_3;
    if (local_14 < param_3) {
      iVar2 = local_14;
    }
    FUN_004113d4(param_2,iVar1,iVar2);
    FUN_0041140c(param_1,iVar1,iVar2);
  }
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_004114ee;
  puStack_2c = (undefined1 *)0x4114e6;
  FUN_0040271c(iVar1);
  return;
}

