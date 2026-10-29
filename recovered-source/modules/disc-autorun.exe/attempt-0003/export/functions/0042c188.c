/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c188 FUN_0042c188
 * Signature and identifiers may be inferred. Body: 0042c188-0042c1d2
 * Decompiler message: 
 */

void FUN_0042c188(int *param_1,int *param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  
  if (param_2 != (int *)param_1[9]) {
    if (param_1 == param_2) {
      piVar1 = FUN_0040b130((int *)&DAT_0040e188,'\x01',(undefined4 *)PTR_PTR_0047ccc0);
      FUN_0040359c(piVar1);
      param_3 = extraout_ECX;
    }
    if ((int *)param_1[9] != (int *)0x0) {
      FUN_0042f244((int *)param_1[9],param_1);
      param_3 = extraout_ECX_00;
    }
    if (param_2 != (int *)0x0) {
      FUN_0042f170(param_2,param_1,param_3);
      FUN_0042ba00((int)param_1);
    }
  }
  return;
}

