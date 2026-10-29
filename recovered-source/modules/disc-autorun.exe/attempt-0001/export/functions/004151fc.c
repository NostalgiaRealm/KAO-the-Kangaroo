/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004151fc FUN_004151fc
 * Signature and identifiers may be inferred. Body: 004151fc-00415250
 * Decompiler message: 
 */

void FUN_004151fc(void)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x41520c;
  puVar1 = (undefined4 *)FUN_0040fc20(DAT_0047d628);
  puStack_18 = &LAB_00415251;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar3 = puVar1[2];
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    puStack_14 = &stack0xfffffffc;
    do {
      piVar2 = (int *)FUN_0040f860(puVar1,iVar4);
      FUN_00402e44(piVar2);
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00415258;
  puStack_18 = (undefined1 *)0x415250;
  FUN_0040fc84(DAT_0047d628);
  return;
}

