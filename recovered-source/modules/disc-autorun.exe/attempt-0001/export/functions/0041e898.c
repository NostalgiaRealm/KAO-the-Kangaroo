/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041e898 FUN_0041e898
 * Signature and identifiers may be inferred. Body: 0041e898-0041e90d
 * Decompiler message: 
 */

undefined4 FUN_0041e898(void)

{
  undefined4 uVar1;
  int iVar2;
  int *in_stack_00000004;
  byte in_stack_00000008;
  
  if (DAT_0047d6e6 == '\0') {
    DAT_0047d6c4 = (code *)FUN_0041e728(2,DAT_0047d6c4,"MonitorFromRect");
    uVar1 = (*DAT_0047d6c4)();
    return uVar1;
  }
  if ((in_stack_00000008 & 3) == 0) {
    if (in_stack_00000004[2] < 1) {
      return 0;
    }
    if (in_stack_00000004[3] < 1) {
      return 0;
    }
    iVar2 = (*DAT_0047d6bc)();
    if (iVar2 <= *in_stack_00000004) {
      return 0;
    }
    iVar2 = (*DAT_0047d6bc)();
    if (iVar2 <= in_stack_00000004[1]) {
      return 0;
    }
  }
  return 0x12340042;
}

