/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00478edc reviewed_launcher_00478edc
 * Signature and identifiers may be inferred. Body: 00478edc-00478f3a
 * Decompiler message: 
 */

void reviewed_launcher_00478edc(int *param_1)

{
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined *puStack_14;
  undefined1 *puStack_10;
  uint *puStack_8;
  
  puStack_10 = &stack0xfffffffc;
  puStack_8 = (uint *)0x0;
  puStack_14 = &UNK_00478f3b;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  cVar1 = func_0x004779a4(param_1);
  if (cVar1 == '\0') {
    FUN_00459094(0x478f50,&puStack_8);
    FUN_0044e604(puStack_8);
    FUN_0044a460();
  }
  FUN_00478f5c(param_1);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &UNK_00478f42;
  puStack_14 = (undefined *)0x478f3a;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

