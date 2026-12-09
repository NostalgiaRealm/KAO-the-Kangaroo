/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00426960 reviewed_launcher_00426960
 * Signature and identifiers may be inferred. Body: 00426960-00426995
 * Decompiler message: 
 */

undefined4 reviewed_launcher_00426960(int param_1)

{
  char cVar1;
  int iVar2;
  
  cVar1 = FUN_00437440(param_1);
  if (cVar1 != '\0') {
    cVar1 = (**(code **)(**(int **)(param_1 + 0x28) + 0xb4))();
    iVar2 = FUN_00402fd4(*(int **)(param_1 + 0x10),(int)&PTR_reviewed_launcher_0043756c_00436db4);
    if (cVar1 == *(char *)(iVar2 + 0x58)) {
      return 1;
    }
  }
  return 0;
}

