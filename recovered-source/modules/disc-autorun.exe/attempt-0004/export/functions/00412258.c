/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00412258 FUN_00412258
 * Signature and identifiers may be inferred. Body: 00412258-004122c7
 * Decompiler message: 
 */

void FUN_00412258(int param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x41226a;
  piVar1 = (int *)FUN_0040fc20(DAT_0047d62c);
  puStack_18 = &LAB_004122c8;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar3 = piVar1[2] + -1;
  puStack_14 = &stack0xfffffffc;
  if (-1 < iVar3) {
    do {
      piVar2 = (int *)FUN_0040f860(piVar1,iVar3);
      if ((piVar2[1] == *(int *)(param_1 + 4)) && (piVar2[3] == *(int *)(param_1 + 0xc))) {
        FUN_00402e44(piVar2);
        FUN_0040f750(piVar1,iVar3);
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_004122cf;
  puStack_18 = (undefined1 *)0x4122c7;
  FUN_0040fc84(DAT_0047d62c);
  return;
}

