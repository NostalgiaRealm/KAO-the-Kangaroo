/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437ef4 FUN_00437ef4
 * Signature and identifiers may be inferred. Body: 00437ef4-00437f1e
 * Decompiler message: 
 */

void FUN_00437ef4(int *param_1,HIMAGELIST param_2)

{
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  FUN_00437f94(param_1);
  if (param_2 != (HIMAGELIST)0x0) {
    FUN_00437e34((int)param_1,param_2);
    param_1[0xc] = (int)param_2;
    FUN_00403020(param_1,extraout_EDX,extraout_ECX);
  }
  return;
}

