/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00411ed4 FUN_00411ed4
 * Signature and identifiers may be inferred. Body: 00411ed4-00411f6e;00411f76-00411f7c
 * Decompiler message: 
 */

void FUN_00411ed4(int param_1,char *param_2)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  if (DAT_0047d62c == 0) {
    return;
  }
  puStack_1c = (undefined1 *)0x411efa;
  piVar1 = (int *)FUN_0040fc20(DAT_0047d62c);
  puStack_20 = &LAB_00411f6f;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar4 = piVar1[2] + -1;
  puStack_1c = &stack0xfffffffc;
  if (-1 < iVar4) {
    do {
      piVar2 = (int *)FUN_0040f860(piVar1,iVar4);
      if ((param_1 == 0) || (piVar2[2] == param_1)) {
        if (param_2 != (char *)0x0) {
          uVar3 = FUN_00407f54(param_2,(char *)piVar2[4]);
          if ((char)uVar3 == '\0') goto LAB_00411f51;
        }
        FUN_0040f750(piVar1,iVar4);
        FUN_00402e44(piVar2);
      }
LAB_00411f51:
      iVar4 = iVar4 + -1;
    } while (iVar4 != -1);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = (undefined1 *)0x411f76;
  puStack_20 = (undefined1 *)0x411f6e;
  FUN_0040fc84(DAT_0047d62c);
  return;
}

