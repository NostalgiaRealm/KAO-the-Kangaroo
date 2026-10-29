/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040f504 FUN_0040f504
 * Signature and identifiers may be inferred. Body: 0040f504-0040f575
 * Decompiler message: 
 */

void FUN_0040f504(void)

{
  int iVar1;
  LPVOID pvVar2;
  undefined4 uVar3;
  
  pvVar2 = FUN_004062d0();
  FUN_00402e44(*(int **)((int)pvVar2 + 8));
  pvVar2 = FUN_004062d0();
  uVar3 = FUN_0040f948(*(undefined4 **)((int)pvVar2 + 0xc));
  pvVar2 = FUN_004062d0();
  *(undefined4 *)((int)pvVar2 + 8) = uVar3;
  pvVar2 = FUN_004062d0();
  iVar1 = *(int *)(*(int *)((int)pvVar2 + 0xc) + 8);
  pvVar2 = FUN_004062d0();
  FUN_0040f750(*(int **)((int)pvVar2 + 0xc),iVar1 + -1);
  pvVar2 = FUN_004062d0();
  if (*(int *)(*(int *)((int)pvVar2 + 0xc) + 8) == 0) {
    pvVar2 = FUN_004062d0();
    FUN_0040c3b4((undefined4 *)((int)pvVar2 + 0xc));
  }
  return;
}

