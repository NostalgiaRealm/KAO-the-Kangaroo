/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046ae10 FUN_0046ae10
 * Signature and identifiers may be inferred. Body: 0046ae10-0046afa0
 * Decompiler message: 
 */

undefined4 FUN_0046ae10(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  int *piVar7;
  byte bVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  uint local_28;
  
  iVar1 = *(int *)(param_1 + 0x161);
  iVar2 = *(int *)(param_1 + 0x135);
  uVar3 = *(undefined4 *)(param_1 + 0x13d);
  *(undefined4 *)(iVar1 + 0x10) = **(undefined4 **)(param_1 + 0x14);
  *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(*(int *)(param_1 + 0x14) + 4);
  if ((*(int *)(param_1 + 0xc0) != 0) && (*(int *)(iVar1 + 0x44) == 0)) {
    FUN_0046ac64(iVar1,(char)*(undefined4 *)(iVar1 + 0x48));
  }
  iVar4 = *param_2;
  iVar9 = 0;
  iVar5 = *(int *)(param_1 + 0x131);
  piVar7 = &DAT_0047bf98 + iVar5;
  for (; iVar5 <= iVar2; iVar5 = iVar5 + 1) {
    iVar10 = (int)*(short *)(iVar4 + *piVar7 * 2);
    if (iVar10 == 0) {
      iVar9 = iVar9 + 1;
    }
    else {
      bVar8 = (byte)uVar3;
      if (iVar10 < 0) {
        uVar11 = -iVar10 >> (bVar8 & 0x1f);
        local_28 = ~uVar11;
      }
      else {
        uVar11 = iVar10 >> (bVar8 & 0x1f);
        local_28 = uVar11;
      }
      if (uVar11 == 0) {
        iVar9 = iVar9 + 1;
      }
      else {
        if (*(int *)(iVar1 + 0x38) != 0) {
          FUN_0046ac14(iVar1);
        }
        for (; 0xf < iVar9; iVar9 = iVar9 + -0x10) {
          FUN_0046abbc(iVar1,*(int *)(iVar1 + 0x34),0xf0);
        }
        iVar10 = 1;
        while (uVar11 = (int)uVar11 >> 1, uVar11 != 0) {
          iVar10 = iVar10 + 1;
        }
        FUN_0046abbc(iVar1,*(int *)(iVar1 + 0x34),iVar9 * 0x10 + iVar10);
        FUN_0046ab00(iVar1,local_28,iVar10);
        iVar9 = 0;
      }
    }
    piVar7 = piVar7 + 1;
  }
  if ((0 < iVar9) &&
     (*(int *)(iVar1 + 0x38) = *(int *)(iVar1 + 0x38) + 1, *(int *)(iVar1 + 0x38) == 0x7fff)) {
    FUN_0046ac14(iVar1);
  }
  puVar6 = *(undefined4 **)(param_1 + 0x14);
  *puVar6 = *(undefined4 *)(iVar1 + 0x10);
  puVar6[1] = *(undefined4 *)(iVar1 + 0x14);
  if (*(int *)(param_1 + 0xc0) != 0) {
    if (*(int *)(iVar1 + 0x44) == 0) {
      *(int *)(iVar1 + 0x44) = *(int *)(param_1 + 0xc0);
      *(int *)(iVar1 + 0x48) = *(int *)(iVar1 + 0x48) + 1;
      *(uint *)(iVar1 + 0x48) = *(uint *)(iVar1 + 0x48) & 7;
    }
    *(int *)(iVar1 + 0x44) = *(int *)(iVar1 + 0x44) + -1;
  }
  return 1;
}

