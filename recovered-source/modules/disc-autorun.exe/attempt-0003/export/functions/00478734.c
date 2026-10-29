/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00478734 reviewed_launcher_00478734
 * Signature and identifiers may be inferred. Body: 00478734-0047887f
 * Decompiler message: 
 */

void reviewed_launcher_00478734(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined *puStack_1c;
  undefined1 *puStack_18;
  undefined *puStack_10;
  uint *puStack_c;
  uint *puStack_8;
  
  puStack_18 = &stack0xfffffffc;
  puStack_8 = (uint *)0x0;
  puStack_c = (uint *)0x0;
  puStack_10 = (undefined *)0x0;
  puStack_1c = &UNK_00478880;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  *(undefined4 *)(param_1 + 0x3d8) = 0;
  *(undefined4 *)(param_1 + 0x3dc) = 0;
  *(undefined4 *)(param_1 + 0x3e0) = 0;
  *(undefined4 *)(param_1 + 0x3e4) = 0;
  *(undefined4 *)(param_1 + 1000) = 0;
  *(undefined4 *)(param_1 + 0x3ec) = 0;
  cVar1 = func_0x00477edc(param_1);
  if (cVar1 == '\0') {
    if (*(char *)(param_1 + 0x3d5) == '\0') {
      FUN_00459094(0x478894,&puStack_8);
      FUN_0044e604(puStack_8);
    }
    FUN_0044a460();
  }
  else {
    FUN_004783a0(param_1);
  }
  cVar1 = func_0x00477be0(param_1);
  if (cVar1 == '\0') {
    FUN_00459094(0x4788a8,&puStack_c);
    FUN_0044e604(puStack_c);
    FUN_0044a460();
  }
  else {
    reviewed_launcher_00478ad8(param_1,param_1);
    func_0x0044da60(*(undefined4 *)(param_1 + 0x31c),1);
    func_0x0044da60(*(undefined4 *)(param_1 + 800),1);
    FUN_00425af4(*(int **)(param_1 + 0x304),1);
  }
  reviewed_launcher_0047623c(param_1,0);
  if (*(int *)PTR_DAT_0047cb24 != 0) {
    FUN_00403db4((int *)&puStack_10,*(undefined4 **)PTR_DAT_0047cb24,(undefined4 *)&UNK_004788bc);
    uVar2 = FUN_004084b4(puStack_10);
    if ((char)uVar2 == '\0') {
      FUN_00476874(DAT_0047d92c,1);
    }
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &UNK_00478887;
  puStack_1c = (undefined *)0x47887f;
  FUN_00403b0c((int *)&puStack_10,3);
  return;
}

