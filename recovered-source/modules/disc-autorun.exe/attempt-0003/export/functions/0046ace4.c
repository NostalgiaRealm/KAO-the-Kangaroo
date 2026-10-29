/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046ace4 FUN_0046ace4
 * Signature and identifiers may be inferred. Body: 0046ace4-0046ae0e
 * Decompiler message: 
 */

undefined4 FUN_0046ace4(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int local_20;
  undefined4 *local_14;
  int *local_10;
  
  iVar1 = *(int *)(param_1 + 0x161);
  uVar2 = *(undefined4 *)(param_1 + 0x13d);
  *(undefined4 *)(iVar1 + 0x10) = **(undefined4 **)(param_1 + 0x14);
  *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(*(int *)(param_1 + 0x14) + 4);
  if ((*(int *)(param_1 + 0xc0) != 0) && (*(int *)(iVar1 + 0x44) == 0)) {
    FUN_0046ac64(iVar1,(char)*(undefined4 *)(iVar1 + 0x48));
  }
  local_10 = (int *)(param_1 + 0x109);
  local_14 = param_2;
  for (local_20 = 0; local_20 < *(int *)(param_1 + 0x105); local_20 = local_20 + 1) {
    iVar7 = *local_10;
    iVar3 = *(int *)(param_1 + 0xed + iVar7 * 4);
    iVar8 = (int)*(short *)*local_14 >> ((byte)uVar2 & 0x1f);
    uVar5 = iVar8 - *(int *)(iVar1 + 0x24 + iVar7 * 4);
    *(int *)(iVar1 + 0x24 + iVar7 * 4) = iVar8;
    uVar6 = uVar5;
    if ((int)uVar5 < 0) {
      uVar6 = -uVar5;
      uVar5 = uVar5 - 1;
    }
    iVar7 = 0;
    for (; uVar6 != 0; uVar6 = (int)uVar6 >> 1) {
      iVar7 = iVar7 + 1;
    }
    FUN_0046abbc(iVar1,*(int *)(iVar3 + 0x14),iVar7);
    if (iVar7 != 0) {
      FUN_0046ab00(iVar1,uVar5,iVar7);
    }
    local_10 = local_10 + 1;
    local_14 = local_14 + 1;
  }
  puVar4 = *(undefined4 **)(param_1 + 0x14);
  *puVar4 = *(undefined4 *)(iVar1 + 0x10);
  puVar4[1] = *(undefined4 *)(iVar1 + 0x14);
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

