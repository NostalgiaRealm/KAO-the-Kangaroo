/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b2dc reviewed_launcher_0042b2dc
 * Signature and identifiers may be inferred. Body: 0042b2dc-0042b342
 * Decompiler message: 
 */

void reviewed_launcher_0042b2dc(int param_1)

{
  uint *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  uint *puStack_8;
  
  puStack_10 = &stack0xfffffffc;
  puStack_8 = (uint *)0x0;
  puStack_14 = &LAB_0042b343;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  cVar2 = FUN_0043742c(param_1);
  if (cVar2 != '\0') {
    FUN_0042c2bc(*(int *)(param_1 + 0x18),(int *)&puStack_8);
    puVar1 = puStack_8;
    iVar3 = FUN_00402fd4(*(int **)(param_1 + 0x10),(int)&PTR_reviewed_launcher_0043756c_00436db4);
    FUN_00403e78(puVar1,*(uint **)(iVar3 + 0x54));
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0042b34a;
  puStack_14 = (undefined1 *)0x42b342;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

