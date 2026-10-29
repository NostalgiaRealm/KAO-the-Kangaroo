/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045a3b8 FUN_0045a3b8
 * Signature and identifiers may be inferred. Body: 0045a3b8-0045a3e2
 * Decompiler message: 
 */

undefined4 FUN_0045a3b8(int param_1)

{
  undefined4 uVar1;
  
  if (*(int **)(param_1 + 0x24) != (int *)0x0) {
    uVar1 = (**(code **)(**(int **)(param_1 + 0x24) + 0x2c))();
    return uVar1;
  }
  if (*(char *)(param_1 + 0x3b) == '\0') {
    uVar1 = *(undefined4 *)(*(int *)(param_1 + 0x20) + 0x10);
  }
  else {
    FUN_00459930(param_1);
    uVar1 = *(undefined4 *)(param_1 + 0x28);
  }
  return uVar1;
}

