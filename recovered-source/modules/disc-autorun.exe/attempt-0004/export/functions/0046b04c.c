/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046b04c FUN_0046b04c
 * Signature and identifiers may be inferred. Body: 0046b04c-0046b2a0
 * Decompiler message: 
 */

undefined4 FUN_0046b04c(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  int *piVar8;
  int *piVar9;
  char *pcVar10;
  int iVar11;
  int iVar12;
  int local_12c;
  int local_124;
  int aiStack_110 [64];
  
  iVar1 = *(int *)(param_1 + 0x161);
  iVar2 = *(int *)(param_1 + 0x135);
  uVar3 = *(undefined4 *)(param_1 + 0x13d);
  *(undefined4 *)(iVar1 + 0x10) = **(undefined4 **)(param_1 + 0x14);
  *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(*(int *)(param_1 + 0x14) + 4);
  if ((*(int *)(param_1 + 0xc0) != 0) && (*(int *)(iVar1 + 0x44) == 0)) {
    FUN_0046ac64(iVar1,(char)*(undefined4 *)(iVar1 + 0x48));
  }
  iVar4 = *param_2;
  local_124 = 0;
  iVar5 = *(int *)(param_1 + 0x131);
  piVar9 = aiStack_110 + iVar5;
  piVar8 = &DAT_0047bf98 + iVar5;
  for (; iVar5 <= iVar2; iVar5 = iVar5 + 1) {
    local_12c = (int)*(short *)(iVar4 + *piVar8 * 2);
    if (local_12c < 0) {
      local_12c = -local_12c;
    }
    local_12c = local_12c >> ((byte)uVar3 & 0x1f);
    *piVar9 = local_12c;
    if (local_12c == 1) {
      local_124 = iVar5;
    }
    piVar9 = piVar9 + 1;
    piVar8 = piVar8 + 1;
  }
  pcVar10 = (char *)(*(int *)(iVar1 + 0x40) + *(int *)(iVar1 + 0x3c));
  iVar12 = 0;
  iVar5 = *(int *)(param_1 + 0x131);
  iVar11 = 0;
  piVar8 = &DAT_0047bf98 + iVar5;
  piVar9 = aiStack_110 + iVar5;
  for (; iVar5 <= iVar2; iVar5 = iVar5 + 1) {
    iVar6 = *piVar9;
    if (iVar6 == 0) {
      iVar12 = iVar12 + 1;
    }
    else {
      while ((0xf < iVar12 && (iVar5 <= local_124))) {
        FUN_0046ac14(iVar1);
        FUN_0046abbc(iVar1,*(int *)(iVar1 + 0x34),0xf0);
        iVar12 = iVar12 + -0x10;
        FUN_0046abe8(iVar1,pcVar10,iVar11);
        pcVar10 = *(char **)(iVar1 + 0x40);
        iVar11 = 0;
      }
      if (iVar6 < 2) {
        FUN_0046ac14(iVar1);
        FUN_0046abbc(iVar1,*(int *)(iVar1 + 0x34),iVar12 * 0x10 + 1);
        FUN_0046ab00(iVar1,(uint)(-1 < *(short *)(iVar4 + *piVar8 * 2)),1);
        FUN_0046abe8(iVar1,pcVar10,iVar11);
        pcVar10 = *(char **)(iVar1 + 0x40);
        iVar11 = 0;
        iVar12 = 0;
      }
      else {
        local_12c._0_1_ = (byte)iVar6;
        pcVar10[iVar11] = (byte)local_12c & 1;
        iVar11 = iVar11 + 1;
      }
    }
    piVar8 = piVar8 + 1;
    piVar9 = piVar9 + 1;
  }
  if ((0 < iVar12) || (iVar11 != 0)) {
    *(int *)(iVar1 + 0x38) = *(int *)(iVar1 + 0x38) + 1;
    *(int *)(iVar1 + 0x3c) = *(int *)(iVar1 + 0x3c) + iVar11;
    if ((*(int *)(iVar1 + 0x38) == 0x7fff) || (0x3a9 < *(uint *)(iVar1 + 0x3c))) {
      FUN_0046ac14(iVar1);
    }
  }
  puVar7 = *(undefined4 **)(param_1 + 0x14);
  *puVar7 = *(undefined4 *)(iVar1 + 0x10);
  puVar7[1] = *(undefined4 *)(iVar1 + 0x14);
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

