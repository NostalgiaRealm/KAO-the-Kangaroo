/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043a738 reviewed_launcher_0043a738
 * Signature and identifiers may be inferred. Body: 0043a738-0043a76d
 * Decompiler message: 
 */

undefined4 reviewed_launcher_0043a738(int param_1)

{
  char cVar1;
  int iVar2;
  
  cVar1 = FUN_0043742c(param_1);
  if (cVar1 != '\0') {
    iVar2 = FUN_00402fd4(*(int **)(param_1 + 0x10),(int)&PTR_reviewed_launcher_0043756c_00436db4);
    cVar1 = FUN_0043f2d8(*(undefined4 **)(*(int *)(param_1 + 0x18) + 0x24),
                         *(undefined4 **)(iVar2 + 0x54));
    if (cVar1 != '\0') {
      return 1;
    }
  }
  return 0;
}

