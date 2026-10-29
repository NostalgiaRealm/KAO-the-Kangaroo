/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004037e4 FUN_004037e4
 * Signature and identifiers may be inferred. Body: 004037e4-00403829;0040383e-00403842
 * Decompiler message: 
 */

void FUN_004037e4(void)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  iVar3 = DAT_0047d4ac;
  puStack_14 = &stack0xfffffffc;
  if (DAT_0047d4a8 != 0) {
    iVar1 = *(int *)(DAT_0047d4a8 + 4);
    puStack_18 = &LAB_0040382a;
    uStack_1c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_1c;
    while (0 < iVar3) {
      iVar3 = iVar3 + -1;
      pcVar2 = *(code **)(iVar1 + 4 + iVar3 * 8);
      DAT_0047d4ac = iVar3;
      if (pcVar2 != (code *)0x0) {
        (*pcVar2)();
      }
    }
    *in_FS_OFFSET = uStack_1c;
  }
  return;
}

