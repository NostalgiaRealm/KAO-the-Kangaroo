/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b350 reviewed_launcher_0042b350
 * Signature and identifiers may be inferred. Body: 0042b350-0042b382
 * Decompiler message: 
 */

undefined4 reviewed_launcher_0042b350(int param_1)

{
  char cVar1;
  int iVar2;
  
  cVar1 = FUN_00437454(param_1);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(**(int **)(param_1 + 0x18) + 0x4c))();
    iVar2 = FUN_00402fd4(*(int **)(param_1 + 0x10),(int)&PTR_reviewed_launcher_0043756c_00436db4);
    if (cVar1 == *(char *)(iVar2 + 0x59)) {
      return 1;
    }
  }
  return 0;
}

