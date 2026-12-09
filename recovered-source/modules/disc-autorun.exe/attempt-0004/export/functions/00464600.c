/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00464600 FUN_00464600
 * Signature and identifiers may be inferred. Body: 00464600-004646a5
 * Decompiler message: 
 */

undefined4 FUN_00464600(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  *(undefined4 *)(*param_1 + 0x14) = 0x65;
  (**(code **)(*param_1 + 4))(param_1,1);
  if (*(int *)(*(int *)((int)param_1 + 0x1aa) + 0x50) != 0) {
    *(undefined4 *)(*param_1 + 0x14) = 0x3c;
    (**(code **)*param_1)();
  }
  iVar2 = 0;
  piVar1 = param_1 + 0x38;
  do {
    *(undefined1 *)piVar1 = 0;
    *(undefined1 *)(piVar1 + 4) = 1;
    *(undefined1 *)(piVar1 + 8) = 5;
    iVar2 = iVar2 + 1;
    piVar1 = (int *)((int)piVar1 + 1);
  } while (iVar2 < 0x10);
  param_1[0x44] = 0;
  param_1[9] = 0;
  *(undefined4 *)((int)param_1 + 0x122) = 0;
  param_1[0x45] = 0;
  *(undefined1 *)(param_1 + 0x46) = 0;
  *(undefined2 *)((int)param_1 + 0x119) = 1;
  *(undefined2 *)((int)param_1 + 0x11b) = 1;
  *(undefined4 *)((int)param_1 + 0x11d) = 0;
  *(undefined1 *)((int)param_1 + 0x121) = 0;
  *(undefined4 *)(*(int *)((int)param_1 + 0x1aa) + 0x50) = 1;
  return 1;
}

