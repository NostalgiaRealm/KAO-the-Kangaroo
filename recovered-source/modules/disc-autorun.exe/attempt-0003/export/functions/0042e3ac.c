/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042e3ac reviewed_launcher_0042e3ac
 * Signature and identifiers may be inferred. Body: 0042e3ac-0042e3dd
 * Decompiler message: 
 */

undefined4 reviewed_launcher_0042e3ac(int param_1)

{
  char cVar1;
  int iVar2;
  
  cVar1 = FUN_00437468(param_1);
  if (cVar1 != '\0') {
    iVar2 = FUN_00402fd4(*(int **)(param_1 + 0x10),(int)&PTR_reviewed_launcher_0043756c_00436db4);
    if (*(int *)(iVar2 + 0x5c) == *(int *)(*(int *)(param_1 + 0x20) + 0x150)) {
      return CONCAT31((int3)((uint)*(int *)(iVar2 + 0x5c) >> 8),1);
    }
  }
  return 0;
}

