/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041dcbc FUN_0041dcbc
 * Signature and identifiers may be inferred. Body: 0041dcbc-0041dcfb;0041dd13-0041dd2e
 * Decompiler message: 
 */

void FUN_0041dcbc(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  
  uStack_18 = 0x41dcd5;
  iVar1 = FUN_00402e14((int *)&PTR_reviewed_launcher_0041d948_0041611c,'\x01',param_3);
  puStack_1c = &LAB_0041dcfc;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  *(undefined4 *)(iVar1 + 8) = param_2;
  *(undefined4 *)(iVar1 + 0xc) = param_3;
  *in_FS_OFFSET = uStack_20;
  uStack_18 = 0x41dd1b;
  FUN_0041b494(iVar1);
  uStack_18 = 0x41dd23;
  FUN_0041b498(*(int **)(param_1 + 0x20));
  *(int *)(param_1 + 0x20) = iVar1;
  return;
}

