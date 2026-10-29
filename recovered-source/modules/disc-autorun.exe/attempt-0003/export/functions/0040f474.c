/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040f474 FUN_0040f474
 * Signature and identifiers may be inferred. Body: 0040f474-0040f4d3
 * Decompiler message: 
 */

void FUN_0040f474(void)

{
  int iVar1;
  LPVOID pvVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  
  pvVar2 = FUN_004062d0();
  if (*(int *)((int)pvVar2 + 0xc) == 0) {
    uVar3 = FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',extraout_ECX);
    pvVar2 = FUN_004062d0();
    *(undefined4 *)((int)pvVar2 + 0xc) = uVar3;
  }
  pvVar2 = FUN_004062d0();
  iVar1 = *(int *)((int)pvVar2 + 8);
  pvVar2 = FUN_004062d0();
  FUN_0040f704(*(int **)((int)pvVar2 + 0xc),iVar1);
  uVar3 = FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',extraout_ECX_00);
  pvVar2 = FUN_004062d0();
  *(undefined4 *)((int)pvVar2 + 8) = uVar3;
  return;
}

