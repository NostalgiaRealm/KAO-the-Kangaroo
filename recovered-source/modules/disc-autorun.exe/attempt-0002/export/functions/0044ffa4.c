/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044ffa4 FUN_0044ffa4
 * Signature and identifiers may be inferred. Body: 0044ffa4-00450021
 * Decompiler message: 
 */

void FUN_0044ffa4(uint param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  uint uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined *local_8;
  
  puStack_14 = &stack0xfffffffc;
  local_8 = (undefined *)0x0;
  puStack_18 = &LAB_00450022;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  uVar2 = param_1 & 0x7f;
  if ((&DAT_0047d858)[uVar2] == 0) {
    piVar1 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',param_3);
    (&DAT_0047d858)[uVar2] = piVar1;
    FUN_00403ca0((int *)&local_8,*(char **)(&DAT_0047bb18 + uVar2 * 4));
    FUN_0041c914((&DAT_0047d858)[param_1 & 0xff],DAT_0047d4d8,local_8);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00450029;
  puStack_18 = (undefined1 *)0x450021;
  FUN_00403ae8((int *)&local_8);
  return;
}

