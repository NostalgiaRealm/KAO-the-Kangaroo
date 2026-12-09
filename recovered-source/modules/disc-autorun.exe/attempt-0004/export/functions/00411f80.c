/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00411f80 FUN_00411f80
 * Signature and identifiers may be inferred. Body: 00411f80-00411ff6;00411ffe-00412003
 * Decompiler message: 
 */

void FUN_00411f80(int param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  if (DAT_0047d62c != 0) {
    puStack_18 = (undefined1 *)0x411f9d;
    piVar1 = (int *)FUN_0040fc20(DAT_0047d62c);
    puStack_1c = &LAB_00411ff7;
    uStack_20 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_20;
    iVar3 = piVar1[2] + -1;
    puStack_18 = &stack0xfffffffc;
    if (-1 < iVar3) {
      do {
        piVar2 = (int *)FUN_0040f860(piVar1,iVar3);
        if (piVar2[1] == param_1) {
          FUN_0040f750(piVar1,iVar3);
          FUN_00402e44(piVar2);
        }
        iVar3 = iVar3 + -1;
      } while (iVar3 != -1);
    }
    *in_FS_OFFSET = uStack_20;
    puStack_18 = (undefined1 *)0x411ffe;
    puStack_1c = (undefined1 *)0x411ff6;
    FUN_0040fc84(DAT_0047d62c);
    return;
  }
  return;
}

