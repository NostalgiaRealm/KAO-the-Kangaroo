/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004057e4 gap_routine_004057e4
 * Signature and identifiers may be inferred. Body: 004057e4-00405808
 * Decompiler message: 
 */

void gap_routine_004057e4(int param_1)

{
  LPVOID pvVar1;
  int iVar2;
  
  if (*(int *)(param_1 + 4) == 0xd7b2) {
    iVar2 = (**(code **)(param_1 + 0x1c))();
    if (iVar2 != 0) {
LAB_00405804:
      pvVar1 = FUN_004062d0();
      *(int *)((int)pvVar1 + 4) = iVar2;
      return;
    }
  }
  else if (*(int *)(param_1 + 4) != 0xd7b1) {
    iVar2 = 0x67;
    goto LAB_00405804;
  }
  return;
}

