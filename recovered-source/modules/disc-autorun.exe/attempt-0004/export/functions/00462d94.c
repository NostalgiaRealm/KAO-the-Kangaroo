/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00462d94 FUN_00462d94
 * Signature and identifiers may be inferred. Body: 00462d94-00462e20
 * Decompiler message: 
 */

void FUN_00462d94(int param_1,undefined4 param_2,undefined4 *param_3,undefined4 *param_4)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined4 *local_18;
  undefined4 *local_14;
  int local_10;
  
  local_18 = (undefined4 *)*param_4;
  local_14 = param_3;
  for (local_10 = 0; local_10 < *(int *)(param_1 + 0x12a); local_10 = local_10 + 2) {
    puVar2 = (undefined1 *)*local_18;
    puVar4 = puVar2 + *(int *)(param_1 + 0x6c);
    puVar3 = (undefined1 *)*local_14;
    for (; puVar2 < puVar4; puVar2 = puVar2 + 2) {
      uVar1 = *puVar3;
      puVar3 = puVar3 + 1;
      *puVar2 = uVar1;
      puVar2[1] = uVar1;
    }
    FUN_00466164();
    local_14 = local_14 + 1;
    local_18 = local_18 + 2;
  }
  return;
}

