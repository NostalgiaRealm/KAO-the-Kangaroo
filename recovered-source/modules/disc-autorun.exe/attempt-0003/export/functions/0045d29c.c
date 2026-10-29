/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045d29c FUN_0045d29c
 * Signature and identifiers may be inferred. Body: 0045d29c-0045d3b0
 * Decompiler message: 
 */

undefined4 FUN_0045d29c(int param_1,undefined4 *param_2)

{
  int iVar1;
  ushort *puVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  ushort local_34;
  int local_30;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  uint local_1c;
  int local_18;
  int local_14;
  int local_10;
  
  iVar1 = *(int *)(param_1 + 0x1ae);
  uVar5 = *(undefined4 *)(param_1 + 0x18e);
  if (((*(int *)(param_1 + 0x110) == 0) || (*(int *)(iVar1 + 0x28) != 0)) ||
     (iVar4 = FUN_0045cd44(param_1), iVar4 != 0)) {
    local_28 = **(undefined4 **)(param_1 + 0x14);
    local_24 = (*(undefined4 **)(param_1 + 0x14))[1];
    local_20 = *(undefined4 *)(param_1 + 0x192);
    local_10 = iVar1 + 0x10;
    uVar7 = *(uint *)(iVar1 + 8);
    iVar4 = *(int *)(iVar1 + 0xc);
    local_14 = param_1;
    for (local_30 = 0; local_30 < *(int *)(param_1 + 0x156); local_30 = local_30 + 1) {
      puVar2 = (ushort *)*param_2;
      if ((iVar4 < 1) &&
         (iVar6 = FUN_0045dba4(&local_28,uVar7,iVar4,1), iVar4 = local_18, uVar7 = local_1c,
         iVar6 == 0)) {
        return 0;
      }
      iVar4 = iVar4 + -1;
      if (((int)uVar7 >> ((byte)iVar4 & 0x1f) & 1U) != 0) {
        local_34 = (ushort)(1 << ((byte)uVar5 & 0x1f));
        *puVar2 = *puVar2 | local_34;
      }
      param_2 = param_2 + 1;
    }
    puVar3 = *(undefined4 **)(param_1 + 0x14);
    *puVar3 = local_28;
    puVar3[1] = local_24;
    *(undefined4 *)(param_1 + 0x192) = local_20;
    *(uint *)(iVar1 + 8) = uVar7;
    *(int *)(iVar1 + 0xc) = iVar4;
    *(int *)(iVar1 + 0x28) = *(int *)(iVar1 + 0x28) + -1;
    uVar5 = 1;
  }
  else {
    uVar5 = 0;
  }
  return uVar5;
}

