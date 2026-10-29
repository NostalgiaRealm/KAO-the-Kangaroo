/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041fe34 FUN_0041fe34
 * Signature and identifiers may be inferred. Body: 0041fe34-0041fe6f
 * Decompiler message: 
 */

void FUN_0041fe34(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  if (*(int **)(param_1 + 0x10) != (int *)0x0) {
    iVar1 = (**(code **)(**(int **)(param_1 + 0x10) + 0x14))();
    if (-1 < iVar1 + -1) {
      iVar3 = 0;
      do {
        piVar2 = (int *)(**(code **)(**(int **)(param_1 + 0x10) + 0x18))
                                  (*(int **)(param_1 + 0x10),iVar3);
        FUN_00402e44(piVar2);
        iVar3 = iVar3 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    FUN_0040c3b4((undefined4 *)(param_1 + 0x10));
  }
  return;
}

