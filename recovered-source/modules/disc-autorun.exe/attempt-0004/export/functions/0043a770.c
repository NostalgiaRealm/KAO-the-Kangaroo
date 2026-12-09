/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043a770 reviewed_launcher_0043a770
 * Signature and identifiers may be inferred. Body: 0043a770-0043a79e
 * Decompiler message: 
 */

undefined4 reviewed_launcher_0043a770(int param_1)

{
  char cVar1;
  int iVar2;
  
  cVar1 = FUN_00437440(param_1);
  if (cVar1 != '\0') {
    iVar2 = FUN_00402fd4(*(int **)(param_1 + 0x10),(int)&PTR_reviewed_launcher_0043756c_00436db4);
    if (*(char *)(iVar2 + 0x58) == *(char *)(*(int *)(param_1 + 0x18) + 0x2c)) {
      return 1;
    }
  }
  return 0;
}

