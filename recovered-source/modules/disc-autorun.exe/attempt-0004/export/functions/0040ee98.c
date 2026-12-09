/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040ee98 FUN_0040ee98
 * Signature and identifiers may be inferred. Body: 0040ee98-0040ef34;0040ef3c-0040ef45
 * Decompiler message: 
 */

int FUN_0040ee98(int param_1)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x40eeae;
  puVar2 = (undefined4 *)FUN_0040fc20(DAT_0047d620);
  puStack_20 = &LAB_0040ef35;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar5 = puVar2[2];
  puStack_1c = &stack0xfffffffc;
  if (-1 < iVar5 + -1) {
    iVar4 = 0;
    puStack_1c = &stack0xfffffffc;
    do {
      iVar3 = FUN_0040f860(puVar2,iVar4);
      cVar1 = FUN_00402da4(iVar3,param_1);
      if (cVar1 != '\0') {
        FUN_0040363c();
        return iVar3;
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  iVar5 = (**(code **)(*DAT_0047d624 + 0x50))(DAT_0047d624,param_1);
  if (-1 < iVar5) {
    iVar5 = (**(code **)(*DAT_0047d624 + 0x18))(DAT_0047d624,iVar5);
    FUN_0040363c();
    return iVar5;
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = (undefined1 *)0x40ef3c;
  puStack_20 = (undefined1 *)0x40ef34;
  iVar5 = FUN_0040fc84(DAT_0047d620);
  return iVar5;
}

