/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00462d38 FUN_00462d38
 * Signature and identifiers may be inferred. Body: 00462d38-00462d93
 * Decompiler message: 
 */

void FUN_00462d38(int param_1,undefined4 param_2,undefined4 *param_3,undefined4 *param_4)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined4 *local_10;
  int local_c;
  
  local_10 = (undefined4 *)*param_4;
  for (local_c = 0; local_c < *(int *)(param_1 + 0x12a); local_c = local_c + 1) {
    puVar3 = (undefined1 *)*param_3;
    puVar2 = (undefined1 *)*local_10;
    puVar4 = puVar2 + *(int *)(param_1 + 0x6c);
    for (; puVar2 < puVar4; puVar2 = puVar2 + 2) {
      uVar1 = *puVar3;
      puVar3 = puVar3 + 1;
      *puVar2 = uVar1;
      puVar2[1] = uVar1;
    }
    local_10 = local_10 + 1;
    param_3 = param_3 + 1;
  }
  return;
}

