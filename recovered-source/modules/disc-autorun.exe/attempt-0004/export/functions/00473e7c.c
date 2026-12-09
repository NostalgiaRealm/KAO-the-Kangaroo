/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00473e7c reviewed_launcher_00473e7c
 * Signature and identifiers may be inferred. Body: 00473e7c-00473f9c
 * Decompiler message: 
 */

void reviewed_launcher_00473e7c(int param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1f4;
  undefined *puStack_1f0;
  undefined1 *puStack_1ec;
  char *pcStack_1e4;
  undefined *puStack_1e0;
  undefined *puStack_1dc;
  undefined4 auStack_1d8 [115];
  char cStack_9;
  char cStack_8;
  
  puStack_1ec = &stack0xfffffffc;
  pcStack_1e4 = (char *)0x0;
  puStack_1e0 = (undefined *)0x0;
  puStack_1dc = (undefined *)0x0;
  puStack_1f0 = &UNK_00473f9d;
  uStack_1f4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1f4;
  FUN_00473620();
  if (DAT_0047d8e0 != (undefined4 *)0x0) {
    FUN_00403db4((int *)&puStack_1dc,DAT_0047d8e0,(undefined4 *)&UNK_00473fb4);
    uVar1 = FUN_004084b4(puStack_1dc);
    cStack_9 = (char)uVar1;
    FUN_00403db4((int *)&puStack_1e0,DAT_0047d8e0,(undefined4 *)&UNK_00473fc4);
    uVar1 = FUN_004084b4(puStack_1e0);
    cStack_8 = (char)uVar1;
    if ((cStack_9 != '\0') && (cStack_8 != '\0')) {
      func_0x0044d36c(*(undefined4 *)(param_1 + 0x2dc),0);
      FUN_00476874(*(int *)PTR_DAT_0047cde4,1);
      FUN_00403db4((int *)&pcStack_1e4,DAT_0047d8e0,(undefined4 *)&UNK_00473fd8);
      FUN_0040578e(auStack_1d8,pcStack_1e4);
      FUN_00405a16((undefined *)auStack_1d8);
      puVar2 = (undefined *)FUN_00404100((undefined *)auStack_1d8,"LS = TRUE");
      FUN_00405aef(puVar2);
      FUN_00405830((undefined *)auStack_1d8);
    }
  }
  *in_FS_OFFSET = uStack_1f4;
  puStack_1ec = &UNK_00473fa4;
  puStack_1f0 = (undefined *)0x473f9c;
  FUN_00403b0c((int *)&pcStack_1e4,3);
  return;
}

