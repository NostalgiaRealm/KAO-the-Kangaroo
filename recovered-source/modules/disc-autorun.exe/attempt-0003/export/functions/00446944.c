/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00446944 reviewed_launcher_00446944
 * Signature and identifiers may be inferred. Body: 00446944-004469c6
 * Decompiler message: 
 */

void reviewed_launcher_00446944(int param_1,int param_2)

{
  int iVar1;
  undefined1 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = &stack0xfffffffc;
  iVar1 = *(int *)(param_2 + 8);
  if ((((*(ushort *)(param_1 + 0x20) & 10) == 0) && ((*(byte *)(iVar1 + 0x18) & 1) == 0)) &&
     ((*(int *)(iVar1 + 0x10) != *(int *)(param_1 + 0x38) ||
      (*(int *)(iVar1 + 0x14) != *(int *)(param_1 + 0x3c))))) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  *(undefined1 *)(param_1 + 0x212) = uVar2;
  puStack_18 = &UNK_004469c7;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  reviewed_launcher_00430794(param_1,param_2);
  *in_FS_OFFSET = uStack_1c;
  *(undefined1 *)(param_1 + 0x212) = 0;
  return;
}

