/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044a0cc FUN_0044a0cc
 * Signature and identifiers may be inferred. Body: 0044a0cc-0044a0fa
 * Decompiler message: 
 */

undefined4 FUN_0044a0cc(int param_1,undefined4 param_2)

{
  int *piVar1;
  char cVar2;
  
  piVar1 = *(int **)(param_1 + 0x74);
  if (piVar1 != (int *)0x0) {
    cVar2 = (**(code **)(*piVar1 + 0xc4))(piVar1,param_2);
    if (cVar2 != '\0') {
      FUN_0044aea4(param_1);
    }
  }
  return 0;
}

