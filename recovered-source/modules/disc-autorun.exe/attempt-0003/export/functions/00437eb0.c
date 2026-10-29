/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437eb0 FUN_00437eb0
 * Signature and identifiers may be inferred. Body: 00437eb0-00437ef3
 * Decompiler message: 
 */

void FUN_00437eb0(int *param_1,int param_2)

{
  bool bVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  if (param_2 != param_1[9]) {
    param_1[9] = param_2;
    bVar1 = FUN_00437d5c((int)param_1);
    if (bVar1) {
      ImageList_SetIconSize((HIMAGELIST)param_1[0xc],param_1[10],param_1[9]);
    }
    FUN_00438524(param_1);
    FUN_00437d70((int)param_1);
    FUN_00403020(param_1,extraout_EDX,extraout_ECX);
  }
  return;
}

