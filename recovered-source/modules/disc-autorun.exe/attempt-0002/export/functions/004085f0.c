/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004085f0 FUN_004085f0
 * Signature and identifiers may be inferred. Body: 004085f0-0040862b
 * Decompiler message: 
 */

void FUN_004085f0(undefined *param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = FUN_00408534(&DAT_00408634,param_1);
  if ((iVar1 < 1) || (param_1[iVar1 + -1] != '.')) {
    FUN_00403ae8(param_2);
  }
  else {
    FUN_00403f70((int)param_1,iVar1,0x7fffffff,param_2);
  }
  return;
}

