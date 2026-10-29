/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444b24 FUN_00444b24
 * Signature and identifiers may be inferred. Body: 00444b24-00444b80
 * Decompiler message: 
 */

undefined4 FUN_00444b24(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  
  FUN_00432394(param_1);
  iVar1 = (**(code **)PTR_DAT_0047cbd4)();
  iVar2 = FUN_004481d8(DAT_0047d7d4);
  if (-1 < iVar2 + -1) {
    iVar5 = 0;
    do {
      iVar3 = FUN_004481c4(DAT_0047d7d4,iVar5);
      if (iVar1 == *(int *)(iVar3 + 4)) {
        uVar4 = FUN_004481c4(DAT_0047d7d4,iVar5);
        return uVar4;
      }
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return 0;
}

