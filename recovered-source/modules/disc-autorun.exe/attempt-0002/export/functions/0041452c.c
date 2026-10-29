/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041452c FUN_0041452c
 * Signature and identifiers may be inferred. Body: 0041452c-0041457f
 * Decompiler message: 
 */

void FUN_0041452c(int *param_1)

{
  int *piVar1;
  
  while ((undefined4 *)param_1[4] != (undefined4 *)0x0) {
    piVar1 = (int *)FUN_0040f948((undefined4 *)param_1[4]);
    if (((*(byte *)((int)piVar1 + 0x21) & 1) == 0) && ((*(ushort *)(param_1 + 8) & 0x210) != 0x210))
    {
      FUN_00414474((int)param_1,(int)piVar1);
    }
    else {
      FUN_004144f4(param_1,(int)piVar1);
    }
    (**(code **)(*piVar1 + -4))(piVar1,1);
  }
  return;
}

