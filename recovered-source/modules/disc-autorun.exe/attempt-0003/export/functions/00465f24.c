/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00465f24 FUN_00465f24
 * Signature and identifiers may be inferred. Body: 00465f24-00465fb0
 * Decompiler message: 
 */

undefined4 FUN_00465f24(int *param_1)

{
  int iVar1;
  
  if (*(int *)((int)param_1 + 0x192) == 0) {
    iVar1 = FUN_00465a7c(param_1);
    if (iVar1 == 0) {
      return 0;
    }
  }
  if (*(int *)(*(int *)((int)param_1 + 0x1aa) + 0x58) + 0xd0 == *(int *)((int)param_1 + 0x192)) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x61;
    *(undefined4 *)(iVar1 + 0x18) = *(undefined4 *)(*(int *)((int)param_1 + 0x1aa) + 0x58);
    (**(code **)(*param_1 + 4))(param_1,3);
    *(undefined4 *)((int)param_1 + 0x192) = 0;
  }
  else {
    iVar1 = (**(code **)(param_1[5] + 0x14))
                      (param_1,*(undefined4 *)(*(int *)((int)param_1 + 0x1aa) + 0x58));
    if (iVar1 == 0) {
      return 0;
    }
  }
  *(uint *)(*(int *)((int)param_1 + 0x1aa) + 0x58) =
       *(int *)(*(int *)((int)param_1 + 0x1aa) + 0x58) + 1U & 7;
  return 1;
}

