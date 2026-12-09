/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b1f4 reviewed_launcher_0042b1f4
 * Signature and identifiers may be inferred. Body: 0042b1f4-0042b2ba
 * Decompiler message: 
 */

void reviewed_launcher_0042b1f4(int param_1,int *param_2)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 **ppuVar3;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int iStack_20;
  int iStack_1c;
  undefined1 uStack_18;
  int iStack_14;
  undefined1 uStack_10;
  undefined4 *puStack_c;
  undefined1 uStack_5;
  
  puStack_30 = &stack0xfffffffc;
  puStack_c = (undefined4 *)0x0;
  iStack_20 = 0;
  puStack_34 = &LAB_0042b2bb;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  uStack_5 = 1;
  uVar2 = FUN_00402fbc(*(int **)(param_1 + 0x10),(int)&PTR_reviewed_launcher_0043756c_00436db4);
  if ((char)uVar2 != '\0') {
    cVar1 = FUN_00403020(*(int **)(param_1 + 0x10),param_2,extraout_ECX);
    if ((((cVar1 != '\0') && (*(char *)(*(int *)PTR_DAT_0047cc8c + 0x6c) != '\0')) &&
        (*(short *)(*(int *)(param_1 + 0x10) + 0x68) != 0)) && (*param_2 != 0)) {
      ppuVar3 = &puStack_c;
      iStack_1c = *param_2;
      uStack_18 = 0xb;
      FUN_0043a23c(*(ushort *)(*(int *)(param_1 + 0x10) + 0x68),&iStack_20);
      iStack_14 = iStack_20;
      uStack_10 = 0xb;
      FUN_00408e40((byte *)"%s (%s)",&iStack_1c,1,(int *)ppuVar3);
      FUN_00403b3c(param_2,puStack_c);
    }
  }
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0042b2c2;
  puStack_34 = (undefined1 *)0x42b2b2;
  FUN_00403ae8(&iStack_20);
  puStack_34 = (undefined1 *)0x42b2ba;
  FUN_00403ae8((int *)&puStack_c);
  return;
}

