/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004337ac reviewed_launcher_004337ac
 * Signature and identifiers may be inferred. Body: 004337ac-00433836
 * Decompiler message: 
 */

void reviewed_launcher_004337ac(int *param_1)

{
  LONG LVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined *puStack_c;
  undefined *puStack_8;
  
  puStack_14 = &stack0xfffffffc;
  puStack_8 = (undefined *)0x0;
  puStack_c = (undefined *)0x0;
  puStack_18 = &LAB_00433837;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  (**(code **)(*param_1 + -0x10))();
  if ((char)param_1[0x7e] == '\0') {
    FUN_0042c2bc((int)param_1,(int *)&puStack_8);
    LVar1 = FUN_00417d84((int *)param_1[0x7c],puStack_8);
    FUN_0042bb20(param_1,LVar1 + 6);
    FUN_0042c2bc((int)param_1,(int *)&puStack_c);
    LVar1 = FUN_00417da0((int *)param_1[0x7c],puStack_c);
    FUN_0042bb40(param_1,LVar1 + 4);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0043383e;
  puStack_18 = (undefined1 *)0x433836;
  FUN_00403b0c((int *)&puStack_c,2);
  return;
}

