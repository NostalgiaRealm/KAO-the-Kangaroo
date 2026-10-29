/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00462c7c FUN_00462c7c
 * Signature and identifiers may be inferred. Body: 00462c7c-00462d36
 * Decompiler message: 
 */

void FUN_00462c7c(int param_1,int param_2,undefined4 *param_3,int *param_4)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint uVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined4 *local_1c;
  int local_18;
  
  iVar2 = *param_4;
  uVar6 = (uint)*(byte *)(*(int *)(param_1 + 0x1b6) + 0x8c + *(int *)(param_2 + 4));
  uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0x1b6) + 0x96 + *(int *)(param_2 + 4));
  local_1c = param_3;
  for (local_18 = 0; local_18 < *(int *)(param_1 + 0x12a); local_18 = local_18 + uVar3) {
    puVar7 = (undefined1 *)*local_1c;
    puVar4 = *(undefined1 **)(iVar2 + local_18 * 4);
    puVar8 = puVar4 + *(int *)(param_1 + 0x6c);
    while (puVar4 < puVar8) {
      uVar1 = *puVar7;
      puVar7 = puVar7 + 1;
      uVar5 = uVar6;
      if (uVar6 != 0) {
        do {
          *puVar4 = uVar1;
          puVar4 = puVar4 + 1;
          uVar5 = uVar5 - 1;
        } while (0 < (int)uVar5);
      }
    }
    if (1 < uVar3) {
      FUN_00466164();
    }
    local_1c = local_1c + 1;
  }
  return;
}

