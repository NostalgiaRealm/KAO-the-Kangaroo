/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004296d4 FUN_004296d4
 * Signature and identifiers may be inferred. Body: 004296d4-0042970b
 * Decompiler message: 
 */

void FUN_004296d4(undefined4 *param_1,int *param_2)

{
  PCNZCH pCVar1;
  
  pCVar1 = FUN_0040bb24(&DAT_00429714,(undefined *)param_1);
  if (pCVar1 == (PCNZCH)0x0) {
    FUN_00403b3c(param_2,param_1);
  }
  else {
    FUN_00403f70((int)param_1,1,(uint)(pCVar1 + -1),param_2);
  }
  return;
}

