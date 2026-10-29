/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00402734 FUN_00402734
 * Signature and identifiers may be inferred. Body: 00402734-00402780
 * Decompiler message: 
 */

void FUN_00402734(int *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *param_1;
  if (iVar1 != 0) {
    if (param_2 == 0) {
      *param_1 = 0;
      iVar1 = (*(code *)PTR_FUN_0047b020)(iVar1);
      if (iVar1 == 0) {
        return;
      }
      FUN_00402790(CONCAT31((int3)((uint)iVar1 >> 8),2));
      return;
    }
    iVar1 = (*(code *)PTR_FUN_0047b024)(iVar1);
    if (iVar1 != 0) {
      *param_1 = iVar1;
      return;
    }
LAB_00402765:
    FUN_00402790(1);
    return;
  }
  if (param_2 != 0) {
    iVar1 = (*(code *)PTR_FUN_0047b01c)(param_2);
    if (iVar1 == 0) goto LAB_00402765;
    *param_1 = iVar1;
  }
  return;
}

