/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045a2f8 reviewed_launcher_0045a2f8
 * Signature and identifiers may be inferred. Body: 0045a2f8-0045a320
 * Decompiler message: 
 */

undefined4 reviewed_launcher_0045a2f8(int param_1)

{
  char cVar1;
  
  if (*(int *)(*(int *)(param_1 + 0x20) + 8) != 0) {
    return 0;
  }
  if ((*(int **)(param_1 + 0x24) != (int *)0x0) &&
     (cVar1 = (**(code **)(**(int **)(param_1 + 0x24) + 0x1c))(), cVar1 == '\0')) {
    return 0;
  }
  return 1;
}

