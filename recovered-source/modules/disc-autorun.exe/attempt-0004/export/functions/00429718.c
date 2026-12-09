/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00429718 FUN_00429718
 * Signature and identifiers may be inferred. Body: 00429718-0042974f
 * Decompiler message: 
 */

void FUN_00429718(undefined4 *param_1,int *param_2)

{
  PCNZCH pCVar1;
  
  pCVar1 = FUN_0040bb24(&DAT_00429758,(undefined *)param_1);
  if (pCVar1 == (PCNZCH)0x0) {
    FUN_00403b3c(param_2,param_1);
  }
  else {
    FUN_00403f70((int)param_1,(int)(pCVar1 + 1),0x7fffffff,param_2);
  }
  return;
}

